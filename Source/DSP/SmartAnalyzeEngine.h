#pragma once
#include "BandCount.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>
#include "DynamicSplitBand.h"
#include "StructuralSplitter.h"
#include "SmartAnalyzeTypes.h"
#include "SmartPlanner.h"

namespace fidiu {

/**
 * Deterministic Zero-Latency Psychoacoustic Smart Analyze Engine for Fidiu Split EQ V2.0.1.
 * - Lock-free Welford spectral accumulation with -60 dBFS silence gating.
 * - Automatic source classification & surgical Transient/Tonal EQ + Dynamics generation.
 * - Cross-instance ERB unmasking across active DAW plugin instances (All Tracks mode).
 */
class SmartAnalyzeEngine {
public:
    static constexpr size_t kNumBins = 256;

    void prepare(double sampleRate) noexcept {
        sr = std::max(8000.0, sampleRate);
        envCoeff = 1.0 - std::exp(-1.0 / std::max(1.0, 0.015 * sr));
        updateFeatureCoeffs();
        resetStats();
    }

    // mode: 0 Rapid (fixed window, as before), 1 Normal (stops when the plan is stable, 6..30 s), 2 Deep (stops when stable, 15..60 s)
    void startCapture(AnalyzeProfile profile, bool allTracks, bool continuousLearn, int mode = 1) noexcept {
        requestedProfile.store(static_cast<int>(profile), std::memory_order_relaxed);
        allTracksMode.store(allTracks, std::memory_order_relaxed);
        continuousMode.store(continuousLearn, std::memory_order_relaxed);
        listenMode.store(std::clamp(mode, 0, 2), std::memory_order_relaxed);

        const double winSec = (allTracks || profile == AnalyzeProfile::FullMixMaster) ? 6.0 : 3.0;
        targetWindowSec.store(winSec, std::memory_order_relaxed);

        resetStats();
        waitingForAudio.store(true, std::memory_order_relaxed);
        autoReadyTriggered.store(false, std::memory_order_relaxed);
        prelimReady.store(false, std::memory_order_relaxed);
        capturing.store(true, std::memory_order_release);
    }

    void stopCapture() noexcept {
        capturing.store(false, std::memory_order_release);
        waitingForAudio.store(false, std::memory_order_relaxed);
    }

    bool isCapturing() const noexcept { return capturing.load(std::memory_order_acquire); }
    bool isWaitingForAudio() const noexcept { return waitingForAudio.load(std::memory_order_relaxed); }
    bool isAllTracksMode() const noexcept { return allTracksMode.load(std::memory_order_relaxed); }
    bool isContinuousLearn() const noexcept { return continuousMode.load(std::memory_order_relaxed); }
    double getTargetWindowSeconds() const noexcept { return targetWindowSec.load(std::memory_order_relaxed); }
    double getActiveSeconds() const noexcept { return activeSec.load(std::memory_order_relaxed); }
    int getListenMode() const noexcept { return listenMode.load(std::memory_order_relaxed); }
    float getStability01() const noexcept { return stability01.load(std::memory_order_relaxed); }
    void setStyle(int style) noexcept { styleSel.store(std::clamp(style, 0, 2), std::memory_order_relaxed); }
    int getStyle() const noexcept { return styleSel.load(std::memory_order_relaxed); }
    // live source candidates (top 3, percentages sum to <= 100); only meaningful while / after capturing
    const std::array<SourceCandidate, 3>& getLiveCandidates() const noexcept { return liveCandidates; }
    bool hasStatistics() const noexcept { return frameCount >= 10; }

    float getProgress01() const noexcept {
        const double win = std::max(0.5, targetWindowSec.load(std::memory_order_relaxed));
        const double act = activeSec.load(std::memory_order_relaxed);
        if (continuousMode.load(std::memory_order_relaxed)) {
            return static_cast<float>(std::min(1.0, act / win));
        }
        return static_cast<float>(std::clamp(act / win, 0.0, 1.0));
    }

    AnalyzeProfile getRequestedProfile() const noexcept {
        const int idx = std::clamp(requestedProfile.load(std::memory_order_relaxed), 0, kNumAnalyzeProfiles - 1);
        return static_cast<AnalyzeProfile>(idx);
    }

    bool hasPreliminaryResult() const noexcept { return prelimReady.load(std::memory_order_acquire); }
    AnalyzeProfile getPreliminaryProfile() const noexcept {
        return static_cast<AnalyzeProfile>(std::clamp(prelimProfile.load(std::memory_order_relaxed), 1, kNumAnalyzeProfiles - 1));
    }
    int getPreliminaryConfidence() const noexcept {
        return std::clamp(prelimConfidence.load(std::memory_order_relaxed), 50, 99);
    }

    bool consumeAutoReadyTrigger() noexcept {
        return autoReadyTriggered.exchange(false, std::memory_order_acq_rel);
    }

    // Called from audio thread (zero locks, zero allocations)
    inline void processSample(double dryTL, double dryTR, double dryNL, double dryNR) noexcept {
        if (!capturing.load(std::memory_order_acquire)) return;

        const double inL = dryTL + dryNL;
        const double inR = dryTR + dryNR;
        const double sq = 0.5 * (inL * inL + inR * inR);
        blockEnergyEnv += (sq - blockEnergyEnv) * envCoeff;

        // -60 dBFS silence gate (1e-6 power)
        if (blockEnergyEnv < 1.0e-6) {
            waitingForAudio.store(true, std::memory_order_relaxed);
            return;
        }

        waitingForAudio.store(false, std::memory_order_relaxed);
        const double tSq = 0.5 * (dryTL * dryTL + dryTR * dryTR);
        const double nSq = 0.5 * (dryNL * dryNL + dryNR * dryNR);
        transEnergyAccum += tSq;
        tonalEnergyAccum += nSq;
        activeSampleCount += 1;
        accumulateFeatures(dryTL, dryTR, dryNL, dryNR);

        const double sec = static_cast<double>(activeSampleCount) / sr;
        activeSec.store(sec, std::memory_order_relaxed);

        if (!continuousMode.load(std::memory_order_relaxed) && listenMode.load(std::memory_order_relaxed) == 0
            && sec >= targetWindowSec.load(std::memory_order_relaxed)) {
            autoReadyTriggered.store(true, std::memory_order_release);
        }
    }

    // Called from UI timer thread with 256-bin log-spaced FFT frames
    void pushSpectrumFrame(const std::array<float, kNumBins>& transDb,
                           const std::array<float, kNumBins>& tonalDb,
                           const std::array<float, kNumBins>& combinedDb) noexcept {
        if (!capturing.load(std::memory_order_acquire)) return;
        if (waitingForAudio.load(std::memory_order_relaxed)) return;

        // identical frame (the cached spectrum was not refreshed yet): skip it, so every statistic counts real FFT frames only
        if (hasPrevComb) {
            double diffSum = 0.0;
            for (size_t i = 0; i < kNumBins; ++i) diffSum += std::abs(static_cast<double>(combinedDb[i]) - prevComb[i]);
            if (diffSum < 1.0e-3) return;
        }

        ++frameCount;
        const double invN = 1.0 / static_cast<double>(frameCount);
        for (size_t i = 0; i < kNumBins; ++i) {
            meanTransDb[i] += (static_cast<double>(transDb[i]) - meanTransDb[i]) * invN;
            meanTonalDb[i] += (static_cast<double>(tonalDb[i]) - meanTonalDb[i]) * invN;
            meanCombDb[i]  += (static_cast<double>(combinedDb[i]) - meanCombDb[i]) * invN;
        }

        // frame loudness -> weight (loud sections count fully, quiet intro / breaks count a quarter)
        double pw = 0.0;
        for (size_t i = 20; i < 240; ++i) pw += std::exp(static_cast<double>(combinedDb[i]) * 0.23025850929940457);
        const double frameLevel = 10.0 * std::log10(pw + 1.0e-12);
        levelRef = std::max(frameLevel, levelRef - 0.01);
        const double w = frameLevel >= levelRef - 12.0 ? 1.0 : 0.25;

        // per-bin level histogram (weighted count + weighted sum, so quantiles can return a precise level)
        for (size_t i = 0; i < kNumBins; ++i) {
            const double v = std::clamp(static_cast<double>(combinedDb[i]), kHistLo, kHistLo + kHistStep * kHistBuckets - 1.0e-3);
            const size_t bkt = static_cast<size_t>((v - kHistLo) / kHistStep);
            histW[i * kHistBuckets + bkt] += static_cast<float>(w);
            histS[i * kHistBuckets + bkt] += static_cast<float>(w * v);
            const double vt = std::clamp(static_cast<double>(transDb[i]), kHistLo, kHistLo + kHistStep * kHistBuckets - 1.0e-3), vn = std::clamp(static_cast<double>(tonalDb[i]), kHistLo, kHistLo + kHistStep * kHistBuckets - 1.0e-3);
            histTW[i * kHistBuckets + static_cast<size_t>((vt - kHistLo) / kHistStep)] += static_cast<float>(w);   // per stream (Transient / Tonal) counts, for Dynamic corrections
            histNW[i * kHistBuckets + static_cast<size_t>((vn - kHistLo) / kHistStep)] += static_cast<float>(w);
        }

        // spectral flux and peakiness (used by the source detector)
        if (hasPrevComb) {
            double fl = 0.0; for (size_t i = 30; i < 230; ++i) fl += std::abs(static_cast<double>(combinedDb[i]) - prevComb[i]);
            fluxSum += w * fl / 200.0; fluxW += w;
        }
        {
            double pk = 0.0; int n = 0;
            for (size_t i = 24; i < 232; ++i) { const double p = combinedDb[i] - 0.5 * (combinedDb[i - 6] + combinedDb[i + 6]); if (p > 0.0) pk += p; ++n; }
            peakSum += w * pk / std::max(1, n); peakW += w;
        }
        for (size_t i = 0; i < kNumBins; ++i) prevComb[i] = combinedDb[i];
        hasPrevComb = true;

        if ((frameCount % 15ULL) == 0ULL || frameCount == 10ULL) refreshLiveCandidates();

        // listening progress: Rapid = fixed window (decided on the audio thread); Normal / Deep = stop when the plan stops moving
        const double sec = activeSec.load(std::memory_order_relaxed);
        const bool cont = continuousMode.load(std::memory_order_relaxed);
        const int mode = listenMode.load(std::memory_order_relaxed);
        if (mode == 0) {
            stability01.store(static_cast<float>(std::clamp(sec / std::max(0.5, targetWindowSec.load(std::memory_order_relaxed)), 0.0, 1.0)), std::memory_order_relaxed);
            return;
        }
        const double minSec = mode == 2 ? 15.0 : 6.0, capSec = mode == 2 ? 60.0 : 30.0;
        if (sec >= nextCheckSec && frameCount >= 10) {
            nextCheckSec = sec + 2.0;
            const AnalyzeSolution cur = computeSolution();
            if (havePrevPlan) {
                double delta = 0.0;
                for (size_t k = 0; k < static_cast<size_t>(kCurvePoints); ++k) {
                    delta = std::max(delta, static_cast<double>(std::abs(cur.curveAfter[k] - prevAfter[k])));
                    delta = std::max(delta, 0.5 * static_cast<double>(std::abs(cur.curveMeasured[k] - prevMeasured[k])));
                }
                if (cur.appliedProfile != prevProfile) delta = std::max(delta, 3.0);
                if (cur.correctionCount != prevCorrectionCount) delta = std::max(delta, 0.8);
                rawStability = std::clamp(1.0 - delta / 5.0, 0.0, 1.0);
                ++stableChecks;
            }
            for (size_t k = 0; k < static_cast<size_t>(kCurvePoints); ++k) { prevAfter[k] = cur.curveAfter[k]; prevMeasured[k] = cur.curveMeasured[k]; }
            prevProfile = cur.appliedProfile; prevCorrectionCount = cur.correctionCount; havePrevPlan = true;
        }
        const double disp = rawStability * std::min(1.0, sec / minSec);
        stability01.store(static_cast<float>(disp), std::memory_order_relaxed);
        if (!cont && ((disp >= 0.9 && stableChecks >= 2 && sec >= minSec) || sec >= capSec) && !autoReadyTriggered.load(std::memory_order_relaxed)) {
            stability01.store(sec >= capSec ? std::max(static_cast<float>(disp), 0.9f) : static_cast<float>(disp), std::memory_order_relaxed);
            autoReadyTriggered.store(true, std::memory_order_release);
        }
    }

    AnalyzeFeatures mergedFeatures() const noexcept {
        AnalyzeFeatures f;
        if (!readFeaturesSnapshot(f)) f = AnalyzeFeatures{};
        if (fluxW > 0.0) f.fluxDb = fluxSum / fluxW;
        if (peakW > 0.0) f.peakinessDb = peakSum / peakW;
        return f;
    }

    AnalyzeSolution computeSolution() const noexcept {
        AnalyzeSolution sol;
        sol.valid = true;

        const AnalyzeFeatures f = mergedFeatures();
        const AnalyzeProfile req = getRequestedProfile();
        std::array<SourceCandidate, 3> cands{};
        int conf = 88;
        AnalyzeProfile prof = AnalyzeProfile::FullMixMaster;
        if (req == AnalyzeProfile::AutoDetect) {
            if (f.activeSeconds >= 0.8) { computeCandidates(f, cands); prof = cands[0].profile; conf = cands[0].pct; }
            else { prof = classifySpectrum(conf); cands[0] = { prof, conf }; }
        } else { prof = req; conf = 96; cands[0] = { req, 96 }; }

        const bool unclear = (req == AnalyzeProfile::AutoDetect) && conf < kUnclearPct;
        const AnalyzeProfile used = unclear ? AnalyzeProfile::FullMixMaster : prof;
        sol.appliedProfile = used;
        sol.confidencePct = conf;
        sol.candidates = cands;
        sol.style = styleSel.load(std::memory_order_relaxed);
        configureSourceFromProfile(used, sol);
        initDefaultBandLayout(sol.bands);

        SmartPlanner::Params pr;
        pr.profile = used; pr.unclear = unclear; pr.style = sol.style; pr.known = !unclear; pr.allowDynamic = listenMode.load(std::memory_order_relaxed) != 0;   // Rapid (3 s) is too short to judge how the level moves
        pr.mastered = used == AnalyzeProfile::FullMixMaster && !unclear && f.activeSeconds > 1.0 && f.crestFactorDb < 9.5 && f.peakDb > -1.5;
        PlannerStats st;
        const bool haveStats = frameCount >= 10 && fillStats(st);
        if (haveStats) SmartPlanner::plan(st, f, pr, sol);
        else { sol.mastered = pr.mastered; sol.unclearSource = unclear; for (int k = 0; k < kCurvePoints; ++k) sol.curveFreq[k] = static_cast<float>(20.0 * std::pow(1000.0, k / double(kCurvePoints - 1))); }
        sol.monoSource = f.activeSeconds > 1.0 && f.broadSideToMidDb < -30.0;   // true mono has no Side: Width cannot widen it, the Widening presets (spectral panning) can
        return sol;
    }

    static AnalyzeProfile inferRoleFromMetadata(SourceType src, const char* trackNameUtf8) noexcept {
        if (trackNameUtf8 != nullptr && trackNameUtf8[0] != '\0') {
            std::string lower;
            for (const char* p = trackNameUtf8; *p != '\0'; ++p) {
                char c = *p;
                if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
                lower.push_back(c);
            }
            if (lower.find("kick") != std::string::npos || lower.find("bd") != std::string::npos) return AnalyzeProfile::Kick;
            if (lower.find("snare") != std::string::npos || lower.find("sd") != std::string::npos) return AnalyzeProfile::Snare;
            if (lower.find("clap") != std::string::npos) return AnalyzeProfile::Clap;
            if (lower.find("hat") != std::string::npos || lower.find("cymb") != std::string::npos || lower.find("oh") != std::string::npos) return AnalyzeProfile::HatsCymbals;
            if (lower.find("drum") != std::string::npos) return AnalyzeProfile::DrumsBus;
            if (lower.find("bass") != std::string::npos || lower.find("808") != std::string::npos || lower.find("sub") != std::string::npos) return AnalyzeProfile::Bass;
            if (lower.find("vox") != std::string::npos || lower.find("vocal") != std::string::npos || lower.find("voce") != std::string::npos || lower.find("lead") != std::string::npos) return AnalyzeProfile::Vocals;
            if (lower.find("acoust") != std::string::npos) return AnalyzeProfile::AcousticGuitar;
            if (lower.find("gtr") != std::string::npos || lower.find("guitar") != std::string::npos || lower.find("chitar") != std::string::npos) return AnalyzeProfile::DistortedGuitar;
            if (lower.find("piano") != std::string::npos || lower.find("keys") != std::string::npos) return AnalyzeProfile::Piano;
            if (lower.find("pad") != std::string::npos) return AnalyzeProfile::SynthPad;
            if (lower.find("synth") != std::string::npos) return AnalyzeProfile::SynthLead;
            if (lower.find("string") != std::string::npos) return AnalyzeProfile::Strings;
            if (lower.find("horn") != std::string::npos || lower.find("brass") != std::string::npos || lower.find("sax") != std::string::npos) return AnalyzeProfile::BrassWoodwinds;
        }

        switch (src) {
            case SourceType::Drums:           return AnalyzeProfile::DrumsBus;
            case SourceType::Vocals:          return AnalyzeProfile::Vocals;
            case SourceType::Bass:            return AnalyzeProfile::Bass;
            case SourceType::AcousticGuitar:  return AnalyzeProfile::AcousticGuitar;
            case SourceType::Piano:           return AnalyzeProfile::Piano;
            case SourceType::Percussion:      return AnalyzeProfile::Percussion;
            case SourceType::DistortedGuitar: return AnalyzeProfile::DistortedGuitar;
            case SourceType::Strings:         return AnalyzeProfile::Strings;
            case SourceType::SynthLead:       return AnalyzeProfile::SynthLead;
            case SourceType::SynthPad:        return AnalyzeProfile::SynthPad;
            case SourceType::Horn:
            case SourceType::HornSection:
            case SourceType::Woodwinds:       return AnalyzeProfile::BrassWoodwinds;
            case SourceType::Master:
            default:                          return AnalyzeProfile::FullMixMaster;
        }
    }

    static std::vector<PeerUnmaskInstruction> computeCrossInstanceUnmasking(const std::vector<PeerAnalyzeSnapshot>& snaps) {
        std::vector<PeerUnmaskInstruction> out;
        if (snaps.size() < 2) return out;

        const PeerAnalyzeSnapshot* kickSnap = nullptr;
        const PeerAnalyzeSnapshot* bassSnap = nullptr;
        const PeerAnalyzeSnapshot* vocalSnap = nullptr;

        for (const auto& s : snaps) {
            if (s.role == AnalyzeProfile::Kick) kickSnap = &s;
            else if (s.role == AnalyzeProfile::Bass) bassSnap = &s;
            else if (s.role == AnalyzeProfile::Vocals || s.role == AnalyzeProfile::SynthLead) vocalSnap = &s;
        }

        // Kick vs. Bass complementary ERB pocket (Band 21 = index 20, outside the 12 bands Smart Analyze plans)
        if (kickSnap != nullptr && bassSnap != nullptr && kickSnap->instanceId != bassSnap->instanceId) {
            double clashFreq = 62.0;
            if (kickSnap->hasSpectrum) {
                double maxLow = -120.0;
                for (size_t b = 20; b <= 62; ++b) { // ~35 Hz .. 135 Hz
                    if (kickSnap->combinedDb[b] > maxLow) {
                        maxLow = kickSnap->combinedDb[b];
                        clashFreq = binToFreq(b);
                    }
                }
            }

            PeerUnmaskInstruction bassPocket;
            bassPocket.targetInstanceId = bassSnap->instanceId;
            bassPocket.bandPlan.bandIndex = 20;
            bassPocket.bandPlan.enabled = true;
            bassPocket.bandPlan.type = FilterType::Bell;
            bassPocket.bandPlan.freqHz = std::clamp(clashFreq, 42.0, 125.0);
            bassPocket.bandPlan.q = 2.6;
            bassPocket.bandPlan.slopeIndex = 1;
            bassPocket.bandPlan.baseTransGainDb = 0.0;
            bassPocket.bandPlan.baseTonalGainDb = -2.4;
            bassPocket.bandPlan.dynTonalEnabled = true;
            bassPocket.bandPlan.dynTonalMode = DynamicsMode::Compress;
            bassPocket.bandPlan.baseDynTonalRangeDb = 3.2;
            bassPocket.bandPlan.dynTonalThreshDb = -18.0;
            bassPocket.bandPlan.dynTonalRatio = 3.0;
            bassPocket.bandPlan.scScope = SidechainScope::InBand;
            bassPocket.bandPlan.scSource = SidechainSource::Split;
            out.push_back(bassPocket);

            PeerUnmaskInstruction kickMud;
            kickMud.targetInstanceId = kickSnap->instanceId;
            kickMud.bandPlan.bandIndex = 20;
            kickMud.bandPlan.enabled = true;
            kickMud.bandPlan.type = FilterType::Bell;
            kickMud.bandPlan.freqHz = 250.0;
            kickMud.bandPlan.q = 2.0;
            kickMud.bandPlan.slopeIndex = 1;
            kickMud.bandPlan.baseTransGainDb = 0.0;
            kickMud.bandPlan.baseTonalGainDb = -2.2;
            out.push_back(kickMud);
        }

        // Vocals / Lead vs. Accompaniment Mid/Tonal pocket (Band 22 = index 21)
        if (vocalSnap != nullptr) {
            double presenceFreq = 2400.0;
            if (vocalSnap->hasSpectrum) {
                double maxMid = -120.0;
                for (size_t b = 128; b <= 205; ++b) { // ~800 Hz .. 4.5 kHz
                    if (vocalSnap->combinedDb[b] > maxMid) {
                        maxMid = vocalSnap->combinedDb[b];
                        presenceFreq = binToFreq(b);
                    }
                }
            }

            for (const auto& peer : snaps) {
                if (peer.instanceId == vocalSnap->instanceId) continue;
                if (peer.role == AnalyzeProfile::Kick || peer.role == AnalyzeProfile::Bass || peer.role == AnalyzeProfile::FullMixMaster) continue;

                PeerUnmaskInstruction unmask;
                unmask.targetInstanceId = peer.instanceId;
                unmask.bandPlan.bandIndex = 21;
                unmask.bandPlan.enabled = true;
                unmask.bandPlan.type = FilterType::Bell;
                unmask.bandPlan.freqHz = std::clamp(presenceFreq, 900.0, 4200.0);
                unmask.bandPlan.q = 1.65;
                unmask.bandPlan.slopeIndex = 1;
                unmask.bandPlan.stereoMode = StereoMode::Mid;
                unmask.bandPlan.baseTransGainDb = -0.5;
                unmask.bandPlan.baseTonalGainDb = -2.2;
                unmask.bandPlan.dynTonalEnabled = true;
                unmask.bandPlan.dynTonalMode = DynamicsMode::Compress;
                unmask.bandPlan.baseDynTonalRangeDb = 2.5;
                unmask.bandPlan.dynTonalThreshDb = -20.0;
                unmask.bandPlan.dynTonalRatio = 2.4;
                out.push_back(unmask);
            }
        }

        return out;
    }

    // Latest published feature set (seqlock, safe from the UI thread).
    bool readFeaturesSnapshot(AnalyzeFeatures& out) const noexcept {
        for (int tries = 0; tries < 4; ++tries) {
            const uint64_t s1 = featureSeq.load(std::memory_order_acquire);
            if (s1 == 0 || (s1 & 1ULL) != 0ULL) continue;
            AnalyzeFeatures candidate = publishedFeatures;
            std::atomic_thread_fence(std::memory_order_acquire);
            if (s1 == featureSeq.load(std::memory_order_acquire)) { out = candidate; return true; }
        }
        return false;
    }

    // Prototype classifier over ERB shares + T/N ratio + crest + attack + Side/Mid (V1) + spectral flux and peakiness (V2.2.0).
    // Fills a probability for each of the 16 prototypes (softmax of the match scores).
    static constexpr size_t kProtoCount = 16;
    static void classifyProbabilities(const AnalyzeFeatures& f, bool useExtras, std::array<AnalyzeProfile, kProtoCount>& profiles, std::array<double, kProtoCount>& prob, double sharp = kSoftmaxSharpness) noexcept {
        struct Proto { AnalyzeProfile profile; double sub, low, lowMid, mid, pres, air, ttDb, crestDb, attack, sideDb, flux, peaky; };
        static constexpr std::array<Proto, kProtoCount> kProtos = {{
            { AnalyzeProfile::FullMixMaster,   0.14, 0.22, 0.18, 0.22, 0.14, 0.10, -2.5, 10.0, 0.35,  -9.0, 2.2, 3.0 },
            { AnalyzeProfile::DrumsBus,        0.16, 0.22, 0.14, 0.18, 0.16, 0.14, +2.8, 15.5, 0.72, -11.0, 5.5, 2.2 },
            { AnalyzeProfile::Kick,            0.40, 0.40, 0.09, 0.06, 0.04, 0.01, +3.6, 16.5, 0.80, -24.0, 6.5, 2.5 },
            { AnalyzeProfile::Snare,           0.03, 0.18, 0.22, 0.25, 0.20, 0.12, +4.2, 17.5, 0.86, -16.0, 6.0, 1.5 },
            { AnalyzeProfile::Clap,            0.01, 0.04, 0.12, 0.38, 0.30, 0.15, +5.0, 18.0, 0.90, -10.0, 6.0, 1.2 },
            { AnalyzeProfile::HatsCymbals,     0.01, 0.02, 0.04, 0.11, 0.34, 0.48, +3.2, 15.0, 0.75, -10.0, 5.0, 1.0 },
            { AnalyzeProfile::Percussion,      0.04, 0.12, 0.18, 0.32, 0.22, 0.12, +4.5, 16.8, 0.84, -12.0, 5.5, 2.0 },
            { AnalyzeProfile::Bass,            0.34, 0.42, 0.15, 0.07, 0.015, 0.005, -6.5, 8.0, 0.22, -24.0, 2.8, 5.5 },
            { AnalyzeProfile::Vocals,          0.01, 0.08, 0.22, 0.38, 0.22, 0.09, -2.0, 11.0, 0.38, -20.0, 3.0, 5.0 },
            { AnalyzeProfile::AcousticGuitar,  0.02, 0.14, 0.24, 0.30, 0.19, 0.11, +1.0, 13.0, 0.56, -12.0, 3.0, 5.5 },
            { AnalyzeProfile::DistortedGuitar, 0.03, 0.16, 0.26, 0.34, 0.17, 0.04, -5.5, 6.2,  0.22,  -7.5, 1.8, 3.0 },
            { AnalyzeProfile::Piano,           0.04, 0.18, 0.26, 0.30, 0.15, 0.07, +0.2, 12.8, 0.50, -11.0, 3.2, 6.5 },
            { AnalyzeProfile::SynthLead,       0.03, 0.10, 0.18, 0.36, 0.23, 0.10, -2.2, 8.8,  0.34, -10.0, 2.2, 6.0 },
            { AnalyzeProfile::SynthPad,        0.08, 0.20, 0.26, 0.26, 0.13, 0.07, -10.5, 6.0, 0.10,  -5.5, 1.0, 4.5 },
            { AnalyzeProfile::Strings,         0.03, 0.14, 0.24, 0.32, 0.18, 0.09, -8.5, 7.5,  0.14,  -6.5, 1.4, 5.0 },
            { AnalyzeProfile::BrassWoodwinds,  0.02, 0.11, 0.22, 0.37, 0.21, 0.07, -3.0, 10.5, 0.34, -13.0, 2.5, 5.5 }
        }};
        std::array<double, kProtoCount> scores{}; double maxScore = -1.0e9;
        auto sq = [](double d) noexcept { return d * d; };
        for (size_t i = 0; i < kProtos.size(); ++i) {
            const auto& p = kProtos[i]; double dist = 0.0;
            dist += sq((f.erbShare[0] - p.sub) / 0.11);   dist += sq((f.erbShare[1] - p.low) / 0.12);  dist += sq((f.erbShare[2] - p.lowMid) / 0.11);
            dist += sq((f.erbShare[3] - p.mid) / 0.13);   dist += sq((f.erbShare[4] - p.pres) / 0.11); dist += sq((f.erbShare[5] - p.air) / 0.11);
            dist += sq((f.ttRatioOverallDb - p.ttDb) / 4.8) * 1.35;
            dist += sq((f.crestFactorDb - p.crestDb) / 4.2) * 1.15;
            dist += sq((f.attackSlope - p.attack) / 0.28) * 1.05;
            dist += sq((f.broadSideToMidDb - p.sideDb) / 8.5) * 0.45;
            if (useExtras) { dist += sq((f.fluxDb - p.flux) / 2.6) * 0.45; dist += sq((f.peakinessDb - p.peaky) / 2.6) * 0.45; }
            scores[i] = -0.5 * dist; maxScore = std::max(maxScore, scores[i]); profiles[i] = p.profile;
        }
        double sum = 0.0;
        for (size_t i = 0; i < kProtos.size(); ++i) { prob[i] = std::exp((scores[i] - maxScore) * sharp); sum += prob[i]; }
        for (auto& p : prob) p /= std::max(1.0e-12, sum);
    }

    // Top-3 candidates. Profiles that share a planner family (same target and expectations) are merged, because the plan cannot
    // tell them apart anyway: the percentage is the probability of the family, the label is its most probable member.
    void computeCandidates(const AnalyzeFeatures& f, std::array<SourceCandidate, 3>& out) const noexcept {
        std::array<AnalyzeProfile, kProtoCount> pf{}; std::array<double, kProtoCount> pr{};
        classifyProbabilities(f, frameCount >= 40, pf, pr);
        std::array<double, SmartPlanner::kFamilyCount> fam{}; std::array<size_t, SmartPlanner::kFamilyCount> best{};
        std::array<bool, SmartPlanner::kFamilyCount> seen{};
        for (size_t i = 0; i < kProtoCount; ++i) {
            const size_t k = static_cast<size_t>(SmartPlanner::familyIndex(pf[i]));
            fam[k] += pr[i];
            if (!seen[k] || pr[i] > pr[best[k]]) { best[k] = i; seen[k] = true; }
        }
        std::array<size_t, SmartPlanner::kFamilyCount> idx{}; for (size_t i = 0; i < idx.size(); ++i) idx[i] = i;
        std::partial_sort(idx.begin(), idx.begin() + 3, idx.end(), [&](size_t a, size_t b) { return fam[a] > fam[b]; });
        int used = 0;
        for (size_t k = 0; k < 3; ++k) {
            out[k].profile = seen[idx[k]] ? pf[best[idx[k]]] : AnalyzeProfile::FullMixMaster;
            out[k].pct = static_cast<int>(std::lround(fam[idx[k]] * 100.0)); used += out[k].pct;
        }
        if (used > 100) out[0].pct -= used - 100;
        out[0].pct = std::clamp(out[0].pct, 1, 100);
    }

    static std::pair<AnalyzeProfile, int> classifyFeatures(const AnalyzeFeatures& f) noexcept {
        std::array<AnalyzeProfile, kProtoCount> pf{}; std::array<double, kProtoCount> pr{};
        classifyProbabilities(f, false, pf, pr);
        size_t best = 0; for (size_t i = 1; i < kProtoCount; ++i) if (pr[i] > pr[best]) best = i;
        return { pf[best], std::clamp(static_cast<int>(std::lround(pr[best] * 100.0)), 1, 99) };
    }

private:
    // Uses the time-domain features once >= 0.8 s of active audio is measured, otherwise the 256-bin spectrum rules.
    void refreshLiveCandidates() noexcept {
        const AnalyzeFeatures f = mergedFeatures();
        if (f.activeSeconds < 0.8) return;
        computeCandidates(f, liveCandidates);
        prelimProfile.store(static_cast<int>(liveCandidates[0].profile), std::memory_order_relaxed);
        prelimConfidence.store(liveCandidates[0].pct, std::memory_order_relaxed);
        prelimReady.store(true, std::memory_order_release);
    }

    // quantile of one bin's level distribution (weighted); returns false-free fallback of the running mean when empty
    double quantileDb(size_t bin, double q) const noexcept {
        const float* w = &histW[bin * kHistBuckets]; const float* sm = &histS[bin * kHistBuckets];
        double total = 0.0; for (size_t b = 0; b < kHistBuckets; ++b) total += w[b];
        if (total <= 0.0) return meanCombDb[bin];
        const double target = q * total; double cum = 0.0;
        for (size_t b = 0; b < kHistBuckets; ++b) {
            if (w[b] <= 0.0f) continue;
            if (cum + w[b] >= target) {
                const double mean = sm[b] / w[b]; const double frac = std::clamp((target - cum) / w[b], 0.0, 1.0);
                return mean + (frac - 0.5) * kHistStep * 0.5;
            }
            cum += w[b];
        }
        return meanCombDb[bin];
    }

    // quantile from counts only (bucket resolution 1.75 dB, interpolated inside the bucket)
    double quantileCounts(const float* h, size_t bin, double q) const noexcept {
        const float* w = h + bin * kHistBuckets; double total = 0.0; for (size_t b = 0; b < kHistBuckets; ++b) total += w[b];
        if (total <= 0.0) return -72.0;
        const double target = q * total; double cum = 0.0;
        for (size_t b = 0; b < kHistBuckets; ++b) { if (w[b] <= 0.0f) continue; if (cum + w[b] >= target) return kHistLo + kHistStep * (static_cast<double>(b) + std::clamp((target - cum) / w[b], 0.0, 1.0)); cum += w[b]; }
        return -72.0;
    }

    bool fillStats(PlannerStats& st) const noexcept {
        for (size_t i = 0; i < kNumBins; ++i) {
            st.p25[i] = quantileDb(i, 0.25); st.p50[i] = quantileDb(i, 0.50); st.p90[i] = quantileDb(i, 0.90);
            st.trans[i] = meanTransDb[i]; st.tonal[i] = meanTonalDb[i];
            st.tP50[i] = quantileCounts(histTW.data(), i, 0.50); st.tP90[i] = quantileCounts(histTW.data(), i, 0.90); st.nP50[i] = quantileCounts(histNW.data(), i, 0.50); st.nP90[i] = quantileCounts(histNW.data(), i, 0.90);
        }
        st.streamValid = true; st.valid = true; return true;
    }

    void updateFeatureCoeffs() noexcept {
        auto a = [&](double fc) noexcept { return 1.0 - std::exp(-2.0 * 3.14159265358979323846 * fc / sr); };
        c60 = a(60.0); c110 = a(110.0); c200 = a(200.0); c500 = a(500.0); c2500 = a(2500.0); c6000 = a(6000.0);
        fastEnvCoeff = 1.0 - std::exp(-1.0 / std::max(1.0, 0.0025 * sr));
        slowEnvCoeff = 1.0 - std::exp(-1.0 / std::max(1.0, 0.060 * sr));
        peakFrameLen = std::max(64, static_cast<int>(sr * 0.020));
    }

    void resetFeatures() noexcept {
        tLp200 = tLp2500 = nLp200 = nLp2500 = 0.0; eLp60 = eLp200 = eLp500 = eLp2500 = eLp6000 = 0.0; subMidLp = subSideLp = 0.0;
        featSamples = 0; totalSumInSq = totalPeakSum = framePeak = 0.0; peakFrameCount = 0; frameSampleCounter = 0;
        attackSlopeSum = 0.0; attackSlopeCount = 0; prevFastEnv = fastEnv = slowEnv = 0.0;
        transBandEnergy.fill(0.0); tonalBandEnergy.fill(0.0); erbBandEnergy.fill(0.0);
        subMidEnergy = subSideEnergy = broadMidEnergy = broadSideEnergy = 0.0; maxPeakAbs = 0.0;
        featureSeq.store(0, std::memory_order_release);
    }

    // Audio thread, no allocation / locks: called for every non-silent sample while capturing.
    inline void accumulateFeatures(double tL, double tR, double nL, double nR) noexcept {
        ++featSamples;
        const double inL = tL + nL, inR = tR + nR;
        const double tMono = 0.5 * (tL + tR), nMono = 0.5 * (nL + nR), inMono = tMono + nMono, inAbs = std::abs(inMono);
        totalSumInSq += 0.5 * (inL * inL + inR * inR);
        fastEnv += (inAbs - fastEnv) * fastEnvCoeff; slowEnv += (inAbs - slowEnv) * slowEnvCoeff;
        const double rising = fastEnv - prevFastEnv; prevFastEnv = fastEnv;
        if (rising > 0.0 && slowEnv > 1.0e-5) { attackSlopeSum += std::clamp((rising * sr * 0.005) / (slowEnv + 1.0e-4), 0.0, 8.0); ++attackSlopeCount; }
        framePeak = std::max(framePeak, std::max(std::abs(inL), std::abs(inR))); maxPeakAbs = std::max(maxPeakAbs, framePeak);
        if (++frameSampleCounter >= peakFrameLen) { totalPeakSum += framePeak; ++peakFrameCount; framePeak = 0.0; frameSampleCounter = 0; }
        tLp200 += (tMono - tLp200) * c200; tLp2500 += (tMono - tLp2500) * c2500;
        transBandEnergy[0] += tLp200 * tLp200; transBandEnergy[1] += (tLp2500 - tLp200) * (tLp2500 - tLp200); transBandEnergy[2] += (tMono - tLp2500) * (tMono - tLp2500);
        nLp200 += (nMono - nLp200) * c200; nLp2500 += (nMono - nLp2500) * c2500;
        tonalBandEnergy[0] += nLp200 * nLp200; tonalBandEnergy[1] += (nLp2500 - nLp200) * (nLp2500 - nLp200); tonalBandEnergy[2] += (nMono - nLp2500) * (nMono - nLp2500);
        eLp60 += (inMono - eLp60) * c60; eLp200 += (inMono - eLp200) * c200; eLp500 += (inMono - eLp500) * c500; eLp2500 += (inMono - eLp2500) * c2500; eLp6000 += (inMono - eLp6000) * c6000;
        const double z[6] = { eLp60, eLp200 - eLp60, eLp500 - eLp200, eLp2500 - eLp500, eLp6000 - eLp2500, inMono - eLp6000 };
        for (int i = 0; i < 6; ++i) erbBandEnergy[(size_t) i] += z[i] * z[i];
        const double midS = 0.5 * (inL + inR), sideS = 0.5 * (inL - inR);
        subMidLp += (midS - subMidLp) * c110; subSideLp += (sideS - subSideLp) * c110;
        subMidEnergy += subMidLp * subMidLp; subSideEnergy += subSideLp * subSideLp; broadMidEnergy += midS * midS; broadSideEnergy += sideS * sideS;
        if ((featSamples & 511ULL) == 0ULL) publishFeatures();
    }

    void publishFeatures() noexcept {
        AnalyzeFeatures f; f.activeSeconds = static_cast<double>(featSamples) / std::max(8000.0, sr);
        auto ratioDb = [](double a, double b) noexcept { return std::clamp(10.0 * std::log10((a + 1.0e-12) / (b + 1.0e-12)), -36.0, 36.0); };
        f.ttRatioLowDb = ratioDb(transBandEnergy[0], tonalBandEnergy[0]); f.ttRatioMidDb = ratioDb(transBandEnergy[1], tonalBandEnergy[1]); f.ttRatioHighDb = ratioDb(transBandEnergy[2], tonalBandEnergy[2]);
        f.ttRatioOverallDb = ratioDb(transBandEnergy[0] + transBandEnergy[1] + transBandEnergy[2], tonalBandEnergy[0] + tonalBandEnergy[1] + tonalBandEnergy[2]);
        const double rms = std::sqrt(totalSumInSq / std::max(1.0, static_cast<double>(featSamples)));
        const double avgPeak = peakFrameCount > 0 ? totalPeakSum / static_cast<double>(peakFrameCount) : rms;
        f.crestFactorDb = std::clamp(20.0 * std::log10((avgPeak + 1.0e-9) / (rms + 1.0e-9)), 1.5, 28.0);
        f.attackSlope = attackSlopeCount > 0 ? std::clamp((attackSlopeSum / static_cast<double>(attackSlopeCount)) * 0.25, 0.0, 1.0) : 0.2;
        static constexpr std::array<double, 6> kCentres = { 40.0, 120.0, 320.0, 1250.0, 4000.0, 10500.0 };
        double total = 1.0e-12; for (double e : erbBandEnergy) total += e;
        double logC = 0.0, cum = 0.0; bool found = false; f.spectralRolloff85Hz = 10500.0;
        for (size_t i = 0; i < 6; ++i) {
            const double sh = erbBandEnergy[i] / total; f.erbShare[i] = sh; f.erbDb[i] = 10.0 * std::log10(std::max(1.0e-6, sh));
            logC += sh * std::log2(kCentres[i]); cum += sh; if (!found && cum >= 0.85) { f.spectralRolloff85Hz = kCentres[i]; found = true; }
        }
        f.spectralCentroidHz = std::clamp(std::pow(2.0, logC), 35.0, 16000.0);
        f.subSideToMidDb = ratioDb(subSideEnergy, subMidEnergy); f.broadSideToMidDb = ratioDb(broadSideEnergy, broadMidEnergy);
        f.peakDb = std::clamp(20.0 * std::log10(maxPeakAbs + 1.0e-9), -96.0, 12.0);
        const uint64_t seq = featureSeq.load(std::memory_order_relaxed);
        featureSeq.store(seq + 1ULL, std::memory_order_release); std::atomic_thread_fence(std::memory_order_release);
        publishedFeatures = f;
        std::atomic_thread_fence(std::memory_order_release); featureSeq.store(seq + 2ULL, std::memory_order_release);
    }

    // feature accumulators (audio thread only; published through the seqlock)
    double c60 = 0, c110 = 0, c200 = 0, c500 = 0, c2500 = 0, c6000 = 0, fastEnvCoeff = 0, slowEnvCoeff = 0; int peakFrameLen = 960;
    double tLp200 = 0, tLp2500 = 0, nLp200 = 0, nLp2500 = 0, eLp60 = 0, eLp200 = 0, eLp500 = 0, eLp2500 = 0, eLp6000 = 0, subMidLp = 0, subSideLp = 0;
    uint64_t featSamples = 0, peakFrameCount = 0, attackSlopeCount = 0; int frameSampleCounter = 0;
    double totalSumInSq = 0, totalPeakSum = 0, framePeak = 0, attackSlopeSum = 0, prevFastEnv = 0, fastEnv = 0, slowEnv = 0;
    std::array<double, 3> transBandEnergy{}, tonalBandEnergy{}; std::array<double, 6> erbBandEnergy{};
    double subMidEnergy = 0, subSideEnergy = 0, broadMidEnergy = 0, broadSideEnergy = 0, maxPeakAbs = 0;
    mutable std::atomic<uint64_t> featureSeq{ 0 }; AnalyzeFeatures publishedFeatures;

    double sr = 48000.0;
    double envCoeff = 0.0014;
    double blockEnergyEnv = 0.0;
    double transEnergyAccum = 0.0;
    double tonalEnergyAccum = 0.0;
    uint64_t activeSampleCount = 0;
    uint64_t frameCount = 0;

    std::array<double, kNumBins> meanTransDb{};
    std::array<double, kNumBins> meanTonalDb{};
    std::array<double, kNumBins> meanCombDb{};

    // V2.2.0: robust statistics (UI thread only)
    static constexpr size_t kHistBuckets = 48;
    static constexpr double kHistLo = -78.0, kHistStep = 1.75;
    static constexpr double kSoftmaxSharpness = 1.6;
    static constexpr int kUnclearPct = 60;        // below this family-level confidence the plan uses the neutral target and only safe corrections
    std::array<float, kNumBins * kHistBuckets> histW{}, histS{}, histTW{}, histNW{};
    std::array<double, kNumBins> prevComb{};
    bool hasPrevComb = false;
    double levelRef = -120.0, fluxSum = 0.0, fluxW = 0.0, peakSum = 0.0, peakW = 0.0;
    std::array<SourceCandidate, 3> liveCandidates{};
    double nextCheckSec = 2.0, rawStability = 0.0; int stableChecks = 0; bool havePrevPlan = false;
    std::array<float, kCurvePoints> prevAfter{}, prevMeasured{}; AnalyzeProfile prevProfile = AnalyzeProfile::FullMixMaster; int prevCorrectionCount = 0;
    std::atomic<int> listenMode{ 1 };
    std::atomic<int> styleSel{ 0 };
    std::atomic<float> stability01{ 0.0f };

    std::atomic<bool> capturing{ false };
    std::atomic<bool> waitingForAudio{ false };
    std::atomic<bool> allTracksMode{ false };
    std::atomic<bool> continuousMode{ false };
    std::atomic<int> requestedProfile{ 0 };
    std::atomic<double> targetWindowSec{ 3.0 };
    std::atomic<double> activeSec{ 0.0 };
    std::atomic<bool> autoReadyTriggered{ false };
    std::atomic<bool> prelimReady{ false };
    std::atomic<int> prelimProfile{ static_cast<int>(AnalyzeProfile::FullMixMaster) };
    std::atomic<int> prelimConfidence{ 82 };

    void resetStats() noexcept {
        resetFeatures();
        blockEnergyEnv = 0.0;
        transEnergyAccum = 0.0;
        tonalEnergyAccum = 0.0;
        activeSampleCount = 0;
        frameCount = 0;
        activeSec.store(0.0, std::memory_order_relaxed);
        meanTransDb.fill(-72.0);
        meanTonalDb.fill(-72.0);
        meanCombDb.fill(-72.0);
        histW.fill(0.0f); histS.fill(0.0f); histTW.fill(0.0f); histNW.fill(0.0f); prevComb.fill(-72.0); hasPrevComb = false;
        levelRef = -120.0; fluxSum = fluxW = peakSum = peakW = 0.0;
        liveCandidates = std::array<SourceCandidate, 3>{};
        nextCheckSec = 2.0; rawStability = 0.0; stableChecks = 0; havePrevPlan = false; prevAfter.fill(0.0f); prevMeasured.fill(0.0f); prevCorrectionCount = 0;
        stability01.store(0.0f, std::memory_order_relaxed);
    }

    static inline double binToFreq(size_t b) noexcept {
        const double norm = static_cast<double>(std::min(b, kNumBins - 1)) / static_cast<double>(kNumBins - 1);
        return 10.0 * std::pow(2000.0, norm);
    }

    double bandAvgDb(size_t b0, size_t b1) const noexcept {
        const size_t lo = std::min(b0, kNumBins - 1);
        const size_t hi = std::min(std::max(b0, b1), kNumBins - 1);
        double sum = 0.0;
        for (size_t i = lo; i <= hi; ++i) sum += meanCombDb[i];
        return sum / static_cast<double>(hi - lo + 1);
    }

    AnalyzeProfile classifySpectrum(int& outConfPct) const noexcept {
        if (frameCount == 0) {
            outConfPct = 76;
            return AnalyzeProfile::FullMixMaster;
        }

        const double subDb  = bandAvgDb(14, 52);   // 25 - 110 Hz
        const double lowMid = bandAvgDb(53, 102);  // 110 - 420 Hz
        const double midDb  = bandAvgDb(103, 175); // 420 - 2.6 kHz
        const double highDb = bandAvgDb(176, 236); // 2.6 - 14 kHz

        const double totalE = std::max(1.0e-12, transEnergyAccum + tonalEnergyAccum);
        const double transRatio = transEnergyAccum / totalE;

        if (transRatio > 0.34) {
            if (subDb > midDb + 6.0 && subDb > highDb + 8.0) {
                outConfPct = 91;
                return AnalyzeProfile::Kick;
            }
            if (highDb > subDb + 5.0 && highDb > lowMid + 4.0) {
                outConfPct = 90;
                return AnalyzeProfile::HatsCymbals;
            }
            if (midDb > subDb + 2.0 && transRatio > 0.42) {
                outConfPct = 88;
                return AnalyzeProfile::Snare;
            }
            outConfPct = 87;
            return AnalyzeProfile::DrumsBus;
        }

        if (subDb > midDb + 7.5 && subDb > highDb + 12.0) {
            outConfPct = 92;
            return AnalyzeProfile::Bass;
        }

        if (midDb > subDb + 5.5 && midDb > highDb + 3.5 && transRatio < 0.18) {
            outConfPct = 86;
            return AnalyzeProfile::Vocals;
        }

        if (highDb < lowMid - 14.0 && transRatio < 0.12) {
            outConfPct = 84;
            return AnalyzeProfile::SynthPad;
        }

        outConfPct = 85;
        return AnalyzeProfile::FullMixMaster;
    }

    static void configureSourceFromProfile(AnalyzeProfile prof, AnalyzeSolution& sol) noexcept {
        switch (prof) {
            case AnalyzeProfile::Kick:
            case AnalyzeProfile::Snare:
            case AnalyzeProfile::Clap:
            case AnalyzeProfile::HatsCymbals:
            case AnalyzeProfile::DrumsBus:
                sol.recommendedSourceType = SourceType::Drums;
                sol.recommendedSeparation = 78.0f;
                sol.recommendedDecayMs = 24.0f;
                sol.recommendedSensitivityDb = 1.5f;
                break;
            case AnalyzeProfile::Percussion:
                sol.recommendedSourceType = SourceType::Percussion;
                sol.recommendedSeparation = 84.0f;
                sol.recommendedDecayMs = 18.0f;
                sol.recommendedSensitivityDb = 2.0f;
                break;
            case AnalyzeProfile::Bass:
                sol.recommendedSourceType = SourceType::Bass;
                sol.recommendedSeparation = 70.0f;
                sol.recommendedDecayMs = 38.0f;
                sol.recommendedSensitivityDb = 0.0f;
                break;
            case AnalyzeProfile::Vocals:
                sol.recommendedSourceType = SourceType::Vocals;
                sol.recommendedSeparation = 64.0f;
                sol.recommendedDecayMs = 50.0f;
                sol.recommendedSensitivityDb = 0.5f;
                break;
            case AnalyzeProfile::AcousticGuitar:
                sol.recommendedSourceType = SourceType::AcousticGuitar;
                sol.recommendedSeparation = 74.0f;
                sol.recommendedDecayMs = 32.0f;
                sol.recommendedSensitivityDb = 1.0f;
                break;
            case AnalyzeProfile::DistortedGuitar:
                sol.recommendedSourceType = SourceType::DistortedGuitar;
                sol.recommendedSeparation = 72.0f;
                sol.recommendedDecayMs = 28.0f;
                sol.recommendedSensitivityDb = 1.0f;
                break;
            case AnalyzeProfile::Piano:
                sol.recommendedSourceType = SourceType::Piano;
                sol.recommendedSeparation = 68.0f;
                sol.recommendedDecayMs = 44.0f;
                sol.recommendedSensitivityDb = 0.5f;
                break;
            case AnalyzeProfile::SynthLead:
                sol.recommendedSourceType = SourceType::SynthLead;
                sol.recommendedSeparation = 74.0f;
                sol.recommendedDecayMs = 28.0f;
                sol.recommendedSensitivityDb = 1.0f;
                break;
            case AnalyzeProfile::SynthPad:
                sol.recommendedSourceType = SourceType::SynthPad;
                sol.recommendedSeparation = 52.0f;
                sol.recommendedDecayMs = 92.0f;
                sol.recommendedSensitivityDb = -1.5f;
                break;
            case AnalyzeProfile::Strings:
                sol.recommendedSourceType = SourceType::Strings;
                sol.recommendedSeparation = 56.0f;
                sol.recommendedDecayMs = 74.0f;
                sol.recommendedSensitivityDb = -1.0f;
                break;
            case AnalyzeProfile::BrassWoodwinds:
                sol.recommendedSourceType = SourceType::HornSection;
                sol.recommendedSeparation = 68.0f;
                sol.recommendedDecayMs = 42.0f;
                sol.recommendedSensitivityDb = 0.2f;
                break;
            case AnalyzeProfile::FullMixMaster:
            case AnalyzeProfile::AutoDetect:
            case AnalyzeProfile::Count:
            default:
                sol.recommendedSourceType = SourceType::Master;
                sol.recommendedSeparation = 62.0f;
                sol.recommendedDecayMs = 42.0f;
                sol.recommendedSensitivityDb = 0.0f;
                break;
        }
    }

    static void initDefaultBandLayout(std::array<AnalyzedBandPlan, kNumBands>& bands) noexcept {
        static constexpr double kFreqs[8] = { 30.0, 95.0, 280.0, 1400.0, 3400.0, 10500.0, 180.0, 5600.0 };
        static constexpr FilterType kTypes[8] = {
            FilterType::LowCut, FilterType::Bell, FilterType::Bell, FilterType::Bell,
            FilterType::Bell, FilterType::HighShelf, FilterType::Bell, FilterType::Bell
        };
        for (int i = 0; i < kLegacyBands; ++i) {
            auto& b = bands[static_cast<size_t>(i)];
            b = AnalyzedBandPlan{};
            b.bandIndex = i;
            b.enabled = false;
            b.type = kTypes[i];
            b.freqHz = kFreqs[i];
            b.q = (i == 0 || i == 5) ? 0.72 : 1.35;
            b.slopeIndex = (i == 0) ? 2 : 1;
        }
        // Bands 9..24: disabled, neutral Bell, logically spread; Smart Analyze never turns them on by itself.
        static constexpr double kExtra[kNumBands - kLegacyBands] = {
            40.0, 90.0, 150.0, 200.0, 340.0, 500.0, 700.0, 1000.0, 1800.0, 2200.0, 3200.0, 4500.0, 7000.0, 8500.0, 12000.0, 16000.0 };
        for (int i = kLegacyBands; i < kNumBands; ++i) {
            auto& b = bands[static_cast<size_t>(i)];
            b = AnalyzedBandPlan{};
            b.bandIndex = i;
            b.enabled = false;
            b.type = FilterType::Bell;
            b.freqHz = kExtra[i - kLegacyBands];
            b.q = 1.35;
            b.slopeIndex = 1;
        }
    }

    static void applyProfileCurve(AnalyzeProfile prof, std::array<AnalyzedBandPlan, kNumBands>& b) noexcept {
        // Band 1: Rumble / Side Low-End Cleanup
        b[0].enabled = true;
        b[0].type = FilterType::LowCut;
        b[0].slopeIndex = 2; // 18 dB/oct

        switch (prof) {
            case AnalyzeProfile::FullMixMaster:
                b[0].freqHz = 88.0;
                b[0].slopeIndex = 1; // 12 dB/oct
                b[0].stereoMode = StereoMode::Side; // Clean sub-bass side energy

                b[1].enabled = true; b[1].freqHz = 68.0;  b[1].q = 1.25; b[1].baseTransGainDb = 1.1;  b[1].baseTonalGainDb = 0.4; b[1].stereoMode = StereoMode::Mid;
                b[2].enabled = true; b[2].freqHz = 285.0; b[2].q = 1.85; b[2].baseTransGainDb = 0.0;  b[2].baseTonalGainDb = -1.6;
                b[3].enabled = true; b[3].freqHz = 2600.0;b[3].q = 1.60; b[3].baseTransGainDb = 0.9;  b[3].baseTonalGainDb = -0.8;
                b[5].enabled = true; b[5].freqHz = 11500.0;b[5].q = 0.72;b[5].baseTransGainDb = 0.4;  b[5].baseTonalGainDb = 1.4;
                break;

            case AnalyzeProfile::Kick:
                b[0].freqHz = 28.0;
                b[1].enabled = true; b[1].freqHz = 58.0;  b[1].q = 1.40; b[1].baseTransGainDb = 2.6;  b[1].baseTonalGainDb = 1.5;
                b[2].enabled = true; b[2].freqHz = 260.0; b[2].q = 2.10; b[2].baseTransGainDb = -0.4; b[2].baseTonalGainDb = -3.4;
                b[4].enabled = true; b[4].freqHz = 3600.0;b[4].q = 1.70; b[4].baseTransGainDb = 3.2;  b[4].baseTonalGainDb = -0.8;
                break;

            case AnalyzeProfile::Snare:
            case AnalyzeProfile::Clap:
                b[0].freqHz = 82.0;
                b[1].enabled = true; b[1].freqHz = 195.0; b[1].q = 1.55; b[1].baseTransGainDb = 2.4;  b[1].baseTonalGainDb = 1.2;
                b[2].enabled = true; b[2].freqHz = 420.0; b[2].q = 2.20; b[2].baseTransGainDb = -0.5; b[2].baseTonalGainDb = -2.8;
                b[4].enabled = true; b[4].freqHz = 4200.0;b[4].q = 1.45; b[4].baseTransGainDb = 3.0;  b[4].baseTonalGainDb = 0.6;
                break;

            case AnalyzeProfile::HatsCymbals:
                b[0].freqHz = 240.0; b[0].slopeIndex = 3;
                b[2].enabled = true; b[2].freqHz = 520.0; b[2].q = 1.50; b[2].baseTransGainDb = -1.2; b[2].baseTonalGainDb = -2.6;
                b[4].enabled = true; b[4].freqHz = 5800.0;b[4].q = 2.40; b[4].baseTransGainDb = 0.0;  b[4].baseTonalGainDb = -2.2;
                b[4].dynTonalEnabled = true; b[4].dynTonalMode = DynamicsMode::Compress; b[4].baseDynTonalRangeDb = 3.5; b[4].dynTonalThreshDb = -20.0;
                b[5].enabled = true; b[5].freqHz = 12000.0;b[5].q = 0.72;b[5].baseTransGainDb = 1.4;  b[5].baseTonalGainDb = 1.8;
                break;

            case AnalyzeProfile::DrumsBus:
            case AnalyzeProfile::Percussion:
                b[0].freqHz = 32.0;
                b[1].enabled = true; b[1].freqHz = 72.0;  b[1].q = 1.25; b[1].baseTransGainDb = 2.2;  b[1].baseTonalGainDb = 0.6; b[1].stereoMode = StereoMode::Mid;
                b[2].enabled = true; b[2].freqHz = 290.0; b[2].q = 1.80; b[2].baseTransGainDb = -0.5; b[2].baseTonalGainDb = -2.4;
                b[4].enabled = true; b[4].freqHz = 3400.0;b[4].q = 1.50; b[4].baseTransGainDb = 2.6;  b[4].baseTonalGainDb = -0.6;
                b[5].enabled = true; b[5].freqHz = 10500.0;b[5].q = 0.72;b[5].baseTransGainDb = 1.4;  b[5].baseTonalGainDb = 1.2;
                break;

            case AnalyzeProfile::Bass:
                b[0].freqHz = 26.0;
                b[1].enabled = true; b[1].freqHz = 64.0;  b[1].q = 1.30; b[1].baseTransGainDb = 0.8;  b[1].baseTonalGainDb = 2.2; b[1].stereoMode = StereoMode::Mid;
                b[2].enabled = true; b[2].freqHz = 240.0; b[2].q = 1.90; b[2].baseTransGainDb = -0.6; b[2].baseTonalGainDb = -2.5;
                b[3].enabled = true; b[3].freqHz = 1350.0;b[3].q = 1.50; b[3].baseTransGainDb = 2.6;  b[3].baseTonalGainDb = 0.4;
                break;

            case AnalyzeProfile::Vocals:
                b[0].freqHz = 85.0;
                b[2].enabled = true; b[2].freqHz = 270.0; b[2].q = 2.10; b[2].baseTransGainDb = -0.4; b[2].baseTonalGainDb = -2.4;
                b[3].enabled = true; b[3].freqHz = 2200.0;b[3].q = 1.45; b[3].baseTransGainDb = 0.8;  b[3].baseTonalGainDb = 2.0;
                b[4].enabled = true; b[4].freqHz = 6800.0;b[4].q = 2.80; b[4].baseTransGainDb = -1.2; b[4].baseTonalGainDb = 0.0;
                b[4].dynTransEnabled = true; b[4].dynTransMode = DynamicsMode::Compress; b[4].baseDynTransRangeDb = 4.0; b[4].dynTransThreshDb = -22.0;
                b[5].enabled = true; b[5].freqHz = 11500.0;b[5].q = 0.72;b[5].baseTransGainDb = -0.6; b[5].baseTonalGainDb = 2.4;
                break;

            case AnalyzeProfile::AcousticGuitar:
            case AnalyzeProfile::Piano:
                b[0].freqHz = 65.0;
                b[2].enabled = true; b[2].freqHz = 250.0; b[2].q = 1.95; b[2].baseTransGainDb = -0.5; b[2].baseTonalGainDb = -2.2;
                b[3].enabled = true; b[3].freqHz = 1800.0;b[3].q = 1.45; b[3].baseTransGainDb = 1.6;  b[3].baseTonalGainDb = 1.0;
                b[5].enabled = true; b[5].freqHz = 10000.0;b[5].q = 0.72;b[5].baseTransGainDb = 1.4;  b[5].baseTonalGainDb = 2.0;
                break;

            case AnalyzeProfile::DistortedGuitar:
                b[0].freqHz = 95.0;
                b[2].enabled = true; b[2].freqHz = 280.0; b[2].q = 1.85; b[2].baseTransGainDb = -0.8; b[2].baseTonalGainDb = -2.8;
                b[3].enabled = true; b[3].freqHz = 1600.0;b[3].q = 1.40; b[3].baseTransGainDb = 2.0;  b[3].baseTonalGainDb = 1.2;
                b[4].enabled = true; b[4].freqHz = 4400.0;b[4].q = 2.40; b[4].baseTransGainDb = -1.2; b[4].baseTonalGainDb = -2.2;
                break;

            case AnalyzeProfile::SynthLead:
            case AnalyzeProfile::SynthPad:
            case AnalyzeProfile::Strings:
            case AnalyzeProfile::BrassWoodwinds:
            case AnalyzeProfile::AutoDetect:
            case AnalyzeProfile::Count:
            default:
                b[0].freqHz = 75.0;
                b[2].enabled = true; b[2].freqHz = 310.0; b[2].q = 1.80; b[2].baseTransGainDb = -0.5; b[2].baseTonalGainDb = -2.0;
                b[3].enabled = true; b[3].freqHz = 2100.0;b[3].q = 1.45; b[3].baseTransGainDb = 0.6;  b[3].baseTonalGainDb = 1.6;
                b[5].enabled = true; b[5].freqHz = 10500.0;b[5].q = 0.72;b[5].baseTransGainDb = 0.4;  b[5].baseTonalGainDb = 2.2;
                break;
        }
    }

    void detectAndNotchTonalResonances(std::array<AnalyzedBandPlan, kNumBands>& bands) const noexcept {
        auto findPeakInBins = [&](size_t bStart, size_t bEnd, double& outFreq, double& outPromDb) {
            outFreq = 0.0;
            outPromDb = 0.0;
            for (size_t i = bStart + 2; i + 2 <= bEnd && i + 2 < kNumBins; ++i) {
                const double c = meanTonalDb[i];
                if (c < -56.0) continue;
                if (c < meanTonalDb[i - 1] || c < meanTonalDb[i + 1]) continue;
                const double shoulder = 0.5 * (meanTonalDb[i - 2] + meanTonalDb[i + 2]);
                const double prom = c - shoulder;
                if (prom > outPromDb) {
                    outPromDb = prom;
                    outFreq = binToFreq(i);
                }
            }
        };

        // Boxy low-mid tonal resonance (220 - 450 Hz -> bins ~74..98)
        double lowResFreq = 0.0, lowProm = 0.0;
        findPeakInBins(74, 98, lowResFreq, lowProm);
        if (lowProm > 3.2 && lowResFreq > 180.0) {
            bands[2].enabled = true;
            bands[2].type = FilterType::Bell;
            bands[2].freqHz = lowResFreq;
            bands[2].q = 3.4;
            bands[2].baseTransGainDb = 0.0;
            bands[2].baseTonalGainDb = -std::clamp(lowProm * 0.55, 1.5, 4.5);
        }

        // Harsh upper-mid tonal resonance (2.2 - 4.5 kHz -> bins ~168..194)
        double hiResFreq = 0.0, hiProm = 0.0;
        findPeakInBins(168, 194, hiResFreq, hiProm);
        if (hiProm > 3.2 && hiResFreq > 1800.0) {
            bands[4].enabled = true;
            bands[4].type = FilterType::Bell;
            bands[4].freqHz = hiResFreq;
            bands[4].q = 3.8;
            bands[4].baseTransGainDb = 0.0;
            bands[4].baseTonalGainDb = -std::clamp(hiProm * 0.55, 1.5, 4.5);
        }
    }
};

} // namespace fidiu
