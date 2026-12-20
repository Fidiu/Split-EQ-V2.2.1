#pragma once
// Smart Analyze V2.2.0 planner: pure maths (no JUCE, no allocation on the audio thread; runs on the UI thread).
// Input: robust statistics of the captured spectrum (quantiles per bin) + time-domain features + the source profile.
// Output: a list of corrections (resonances, tonal imbalances, rumble, stereo bass, transient balance, dynamics), each mapped to a band,
// verified against the measurement (a correction that does not bring the sound closer to the target is dropped).
#include "SmartAnalyzeTypes.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace fidiu {

struct PlannerStats {
    static constexpr size_t N = 256;                 // log spaced bins, 10 Hz .. 20 kHz (display domain: +4.5 dB/oct tilt, flat = pink)
    std::array<double, N> p25{}, p50{}, p90{};       // combined level quantiles over time (dB)
    std::array<double, N> trans{}, tonal{};          // mean transient / tonal level (dB)
    std::array<double, N> tP50{}, tP90{}, nP50{}, nP90{};   // per stream (Transient / Tonal) level quantiles over time (dB), for Dynamic corrections
    bool streamValid = false;                        // the per-stream quantiles are filled
    bool valid = false;
};

class SmartPlanner {
public:
    static constexpr size_t N = PlannerStats::N;
    static constexpr double kPi = 3.14159265358979323846;

    static double binFreq(size_t i) noexcept { return 10.0 * std::pow(2000.0, static_cast<double>(i) / 255.0); }
    static double freqToBin(double f) noexcept { return 255.0 * std::log(std::max(10.0, f) / 10.0) / std::log(2000.0); }
    static double octPerBin() noexcept { return std::log2(2000.0) / 255.0; }

    // ---- target curves (display domain, relative; the planner aligns them to the measurement over a reference band) ----
    struct Family { double a[12]; double lo, hi, refLo, refHi; double tolerance; };
    static constexpr double kAnchorF[12] = { 20, 40, 80, 160, 315, 630, 1250, 2500, 5000, 8000, 12500, 18000 };

    // planner family of a profile (profiles of one family share target curve and expectations): 0 mix, 1 drums, 2 kick, 3 snare/clap, 4 hats, 5 bass, 6 vocals, 7 acoustic/piano/strings/brass, 8 distorted guitar, 9 synths
    static constexpr int kFamilyCount = 10;
    static int familyIndex(AnalyzeProfile p) noexcept {
        switch (p) {
            case AnalyzeProfile::DrumsBus: case AnalyzeProfile::Percussion: return 1;
            case AnalyzeProfile::Kick: return 2;
            case AnalyzeProfile::Snare: case AnalyzeProfile::Clap: return 3;
            case AnalyzeProfile::HatsCymbals: return 4;
            case AnalyzeProfile::Bass: return 5;
            case AnalyzeProfile::Vocals: return 6;
            case AnalyzeProfile::AcousticGuitar: case AnalyzeProfile::Piano: case AnalyzeProfile::Strings: case AnalyzeProfile::BrassWoodwinds: return 7;
            case AnalyzeProfile::DistortedGuitar: return 8;
            case AnalyzeProfile::SynthLead: case AnalyzeProfile::SynthPad: return 9;
            default: return 0;
        }
    }
    static const Family& familyFor(AnalyzeProfile p) noexcept {
        static const Family kMix   = { { -12, -4, 0, 1, 0.5, 0, 0, -0.5, -2.5, -4.5, -8, -14 }, 25, 18000, 120, 2500, 2.6 };
        static const Family kDrums = { { -9, -2, 1.5, 0.5, -1, -0.5, 0, 0.5, 0, -1, -4, -10 }, 30, 18000, 100, 5000, 2.8 };
        static const Family kKick  = { { -4, 2, 3, -0.5, -6, -9, -11, -11, -13, -16, -20, -26 }, 25, 6000, 40, 120, 3.2 };
        static const Family kSnare = { { -22, -16, -9, 2, 2, -1, -0.5, 0.5, 0, -1, -4, -10 }, 80, 16000, 150, 5000, 2.8 };
        static const Family kHats  = { { -34, -28, -22, -16, -10, -5, -2, -1, 0, 0, -1.5, -5 }, 1500, 18000, 5000, 12000, 2.8 };
        static const Family kBass  = { { -8, 0, 1.5, -0.5, -4, -8, -10, -12, -14, -18, -24, -30 }, 25, 3000, 40, 200, 3.0 };
        static const Family kVox   = { { -26, -20, -10, -2, 0.5, 0.5, 0, 0.5, -0.5, -2, -4, -9 }, 80, 16000, 200, 4000, 2.5 };
        static const Family kAcou  = { { -18, -10, -4, 0.5, 1, 0.5, 0, -0.5, -2, -3.5, -6, -11 }, 50, 16000, 150, 4000, 2.6 };
        static const Family kDist  = { { -22, -12, -4, 1.5, 1.5, 0.5, 0.5, 0, -1.5, -4, -8, -16 }, 70, 12000, 150, 4000, 2.8 };
        static const Family kSynth = { { -14, -6, -1, 0.5, 0.5, 0, 0, 0, -1, -2.5, -5, -10 }, 40, 18000, 150, 4000, 2.6 };
        switch (p) {
            case AnalyzeProfile::DrumsBus: case AnalyzeProfile::Percussion: return kDrums;
            case AnalyzeProfile::Kick: return kKick;
            case AnalyzeProfile::Snare: case AnalyzeProfile::Clap: return kSnare;
            case AnalyzeProfile::HatsCymbals: return kHats;
            case AnalyzeProfile::Bass: return kBass;
            case AnalyzeProfile::Vocals: return kVox;
            case AnalyzeProfile::AcousticGuitar: case AnalyzeProfile::Piano: case AnalyzeProfile::Strings: case AnalyzeProfile::BrassWoodwinds: return kAcou;
            case AnalyzeProfile::DistortedGuitar: return kDist;
            case AnalyzeProfile::SynthLead: case AnalyzeProfile::SynthPad: return kSynth;
            default: return kMix;
        }
    }

    static double styleOffsetDb(double f, int style) noexcept {
        if (style == static_cast<int>(AnalyzeStyle::Bright)) return 0.75 * std::clamp(std::log2(f / 1000.0), 0.0, 4.0);
        if (style == static_cast<int>(AnalyzeStyle::Warm)) {
            const double x = std::log2(f / 180.0) / 0.7;
            return -0.6 * std::clamp(std::log2(f / 2000.0), 0.0, 3.3) + 1.0 * std::exp(-0.5 * x * x);
        }
        return 0.0;
    }

    static double targetDb(const Family& fam, double f, int style) noexcept {
        const double lf = std::log2(std::max(20.0, f));
        double v;
        if (f <= kAnchorF[0]) v = fam.a[0];
        else if (f >= kAnchorF[11]) v = fam.a[11];
        else {
            int k = 0; while (k < 10 && f > kAnchorF[k + 1]) ++k;
            const double t = (lf - std::log2(kAnchorF[k])) / (std::log2(kAnchorF[k + 1]) - std::log2(kAnchorF[k]));
            v = fam.a[k] + (fam.a[k + 1] - fam.a[k]) * t;
        }
        return v + styleOffsetDb(f, style);
    }

    // expected overall transient/tonal ratio (dB) and crest factor (dB) per profile (same priors as the classifier)
    static double expectedTT(AnalyzeProfile p) noexcept {
        switch (p) {
            case AnalyzeProfile::DrumsBus: return 2.8; case AnalyzeProfile::Kick: return 3.6; case AnalyzeProfile::Snare: return 4.2; case AnalyzeProfile::Clap: return 5.0;
            case AnalyzeProfile::HatsCymbals: return 3.2; case AnalyzeProfile::Percussion: return 4.5; case AnalyzeProfile::Bass: return -6.5; case AnalyzeProfile::Vocals: return -2.0;
            case AnalyzeProfile::AcousticGuitar: return 1.0; case AnalyzeProfile::DistortedGuitar: return -5.5; case AnalyzeProfile::Piano: return 0.2; case AnalyzeProfile::SynthLead: return -2.2;
            case AnalyzeProfile::SynthPad: return -10.5; case AnalyzeProfile::Strings: return -8.5; case AnalyzeProfile::BrassWoodwinds: return -3.0; default: return -2.5;
        }
    }
    static double expectedCrest(AnalyzeProfile p) noexcept {
        switch (p) {
            case AnalyzeProfile::DrumsBus: return 15.5; case AnalyzeProfile::Kick: return 16.5; case AnalyzeProfile::Snare: return 17.5; case AnalyzeProfile::Clap: return 18.0;
            case AnalyzeProfile::HatsCymbals: return 15.0; case AnalyzeProfile::Percussion: return 16.8; case AnalyzeProfile::Bass: return 8.0; case AnalyzeProfile::Vocals: return 11.0;
            case AnalyzeProfile::AcousticGuitar: return 13.0; case AnalyzeProfile::DistortedGuitar: return 6.2; case AnalyzeProfile::Piano: return 12.8; case AnalyzeProfile::SynthLead: return 8.8;
            case AnalyzeProfile::SynthPad: return 6.0; case AnalyzeProfile::Strings: return 7.5; case AnalyzeProfile::BrassWoodwinds: return 10.5; default: return 10.0;
        }
    }

    // ---- filter response model (only used to verify a plan against the measurement; the audio uses the real filters) ----
    struct Cand {
        AnalyzeCorrection c;
        FilterType type = FilterType::Bell;
        int slopeIndex = 1;
        double tGain = 0.0, nGain = 0.0;      // per stream
        StereoMode stereo = StereoMode::Stereo;
        bool spectral = true;                 // verified against the spectrum
        bool dyn = false; bool dynExpand = false; double dynRange = 0.0;
        bool dynamicBand = false; int dynStream = 0; double dynAttack = 0.0, dynRelease = 0.0;   // Dynamic correction (stream 0 Tonal, 1 Transient)
        bool accepted = false;
    };

    static double bandwidthOct(double q) noexcept { return (2.0 / std::log(2.0)) * std::asinh(1.0 / (2.0 * std::max(0.1, q))); }
    static double qFromBandwidth(double bwOct) noexcept { return 1.0 / (2.0 * std::sinh(std::max(0.05, bwOct) * std::log(2.0) * 0.5)); }

    static double responseDb(const Cand& k, double f, double wT) noexcept {
        const double g = wT * k.tGain + (1.0 - wT) * k.nGain;
        const double x = std::log2(f / std::max(10.0, k.c.freqHz));
        switch (k.type) {
            case FilterType::LowCut: {
                static constexpr double kSlope[6] = { 6, 12, 18, 24, 36, 48 };
                const double s = kSlope[std::clamp(k.slopeIndex, 0, 5)];
                if (x >= 0.0) return x < 0.15 ? -3.0 * (1.0 - x / 0.15) : 0.0;
                return std::max(-45.0, -3.0 - s * (-x));
            }
            case FilterType::HighShelf: return g / (1.0 + std::exp(-2.8 * x));
            case FilterType::LowShelf: return g / (1.0 + std::exp(2.8 * x));
            default: {
                const double sigma = std::max(0.05, bandwidthOct(k.c.q) / 2.355);
                return g * std::exp(-0.5 * (x / sigma) * (x / sigma));
            }
        }
    }

    // ---- the planner -------------------------------------------------------------------------------------------------------
    struct Params {
        AnalyzeProfile profile = AnalyzeProfile::FullMixMaster;
        bool unclear = false;           // detection below 70 %: neutral target, gentler corrections
        bool mastered = false;          // limited master: very gentle
        int style = 0;
        bool known = true;              // source known (user selected or detected with confidence)
        bool allowDynamic = true;       // Dynamic corrections need a long enough capture (not in Rapid)
    };

    static void plan(const PlannerStats& st, const AnalyzeFeatures& ft, const Params& pr, AnalyzeSolution& sol) noexcept {
        sol.correctionCount = 0; sol.style = pr.style; sol.unclearSource = pr.unclear; sol.mastered = pr.mastered;
        sol.deviationBeforeDb = sol.deviationAfterDb = 0.0;
        for (int k = 0; k < kCurvePoints; ++k) { sol.curveFreq[k] = static_cast<float>(20.0 * std::pow(1000.0, k / double(kCurvePoints - 1))); sol.curveMeasured[k] = sol.curveTarget[k] = sol.curveAfter[k] = 0.0f; }
        if (!st.valid) return;

        const AnalyzeProfile useProfile = pr.unclear ? AnalyzeProfile::FullMixMaster : pr.profile;
        const Family& fam = familyFor(useProfile);
        const double gentle = pr.unclear ? 0.6 : 1.0;
        const double capCut = pr.mastered ? 1.8 : 4.0, capBoost = pr.mastered ? 1.2 : 3.0, capRes = pr.mastered ? 3.0 : 6.0;

        std::array<double, N> sm{}, fine{}, resSub{}; std::array<double, N> wTs{};
        auto boxcar = [&](const std::array<double, N>& in, std::array<double, N>& out, int r) {
            for (int i = 0; i < static_cast<int>(N); ++i) {
                double s = 0.0; int n = 0;
                for (int d = -r; d <= r; ++d) { const int j = i + d; if (j < 0 || j >= static_cast<int>(N)) continue; s += in[static_cast<size_t>(j)]; ++n; }
                out[static_cast<size_t>(i)] = s / std::max(1, n);
            }
        };
        
        for (size_t i = 0; i < N; ++i) {
            const double pt = std::pow(10.0, st.trans[i] * 0.1), pn = std::pow(10.0, st.tonal[i] * 0.1);
            wTs[i] = std::clamp(pt / std::max(1e-12, pt + pn), 0.0, 1.0);
        }
        auto valid = [&](size_t i) { return st.p50[i] > -64.0; };

        const int iLo = static_cast<int>(std::ceil(freqToBin(fam.lo))), iHi = std::min(static_cast<int>(N) - 1, static_cast<int>(std::floor(freqToBin(fam.hi))));
        const int iRefLo = static_cast<int>(std::ceil(freqToBin(fam.refLo))), iRefHi = std::min(static_cast<int>(N) - 1, static_cast<int>(std::floor(freqToBin(fam.refHi))));
        const int iFloor = static_cast<int>(std::floor(freqToBin(14.0)));

        std::array<Cand, 24> cands{}; int nc = 0;
        auto push = [&](const Cand& c) { if (nc < static_cast<int>(cands.size())) cands[static_cast<size_t>(nc++)] = c; };


        // 3) narrow, steady resonances on the median curve
        {
            struct Pk { int bin; double prom, freq, q; };
            std::array<Pk, 16> pk{}; int np = 0;
            for (int i = std::max(iLo, static_cast<int>(freqToBin(60.0))); i <= std::min(iHi, static_cast<int>(freqToBin(16000.0))); ++i) {
                const size_t u = static_cast<size_t>(i);
                if (!valid(u) || i < 12 || i > static_cast<int>(N) - 13) continue;
                const double c = st.p50[u];
                bool isMax = true; for (int d = -2; d <= 2; ++d) if (d != 0 && st.p50[static_cast<size_t>(i + d)] > c) { isMax = false; break; }
                if (!isMax) continue;
                double side[12]; int m = 0; for (int d = 5; d <= 10; ++d) { side[m++] = st.p50[static_cast<size_t>(i - d)]; side[m++] = st.p50[static_cast<size_t>(i + d)]; }
                std::sort(side, side + 12); const double base = 0.5 * (side[5] + side[6]);
                const double prom = c - base;
                if (prom < 3.5) continue;
                if (st.p50[u] - st.p25[u] > 4.0) continue;                      // not steady: a note, not a resonance
                const double half = base + prom * 0.5; int l = i, r = i;
                while (l > i - 20 && st.p50[static_cast<size_t>(l - 1)] > half) --l;
                while (r < i + 20 && st.p50[static_cast<size_t>(r + 1)] > half) ++r;
                const double bw = static_cast<double>(r - l + 1) * octPerBin();
                if (bw > 0.9) continue;                                          // wide: a tonal imbalance, handled below
                if (np < static_cast<int>(pk.size())) pk[static_cast<size_t>(np++)] = { i, prom, binFreq(u), std::clamp(qFromBandwidth(bw), 1.5, 12.0) };
            }
            std::sort(pk.begin(), pk.begin() + np, [](const Pk& a, const Pk& b) { return a.prom > b.prom; });
            // many steady peaks (chords, harmonic series, sustained pads) are music, not a resonance: only a very prominent one is treated as a problem
            const bool musical = np > 4 || familyIndex(useProfile) == 9;
            const double minProm = musical ? 8.0 : 3.5; const int maxTake = musical ? 1 : 4;
            { int w = 0; for (int a = 0; a < np; ++a) if (pk[static_cast<size_t>(a)].prom >= minProm) pk[static_cast<size_t>(w++)] = pk[static_cast<size_t>(a)]; np = w; }
            int taken = 0; std::array<double, 4> takenF{};
            std::array<Pk, 4> keep{};
            for (int a = 0; a < np && taken < maxTake; ++a) {
                bool near = false; for (int t = 0; t < taken; ++t) if (std::abs(std::log2(pk[static_cast<size_t>(a)].freq / takenF[static_cast<size_t>(t)])) < 0.33) near = true;
                if (near) continue;
                keep[static_cast<size_t>(taken)] = pk[static_cast<size_t>(a)]; takenF[static_cast<size_t>(taken++)] = pk[static_cast<size_t>(a)].freq;
                Cand k; k.c.kind = CorrectionKind::Resonance; k.type = FilterType::Bell; k.c.freqHz = pk[static_cast<size_t>(a)].freq; k.c.q = pk[static_cast<size_t>(a)].q;
                k.c.deviationDb = pk[static_cast<size_t>(a)].prom;
                const double g = -std::clamp(pk[static_cast<size_t>(a)].prom * 0.6, 1.2, capRes) * gentle;
                k.c.gainDb = g; setStreamGains(k, g, wTs[static_cast<size_t>(pk[static_cast<size_t>(a)].bin)]);
                k.c.severity = static_cast<float>(std::clamp(pk[static_cast<size_t>(a)].prom / 12.0, 0.1, 1.0));
                push(k);
            }
                    // remove the narrow peaks from the curve used for the broad analysis, so one problem is not corrected twice
            for (int t = 0; t < taken; ++t) for (size_t i = 0; i < N; ++i) { const double x = std::log2(binFreq(i) / keep[static_cast<size_t>(t)].freq) / std::max(0.04, bandwidthOct(keep[static_cast<size_t>(t)].q) / 2.355); resSub[i] += keep[static_cast<size_t>(t)].prom * std::exp(-0.5 * x * x); }
        }

        {   std::array<double, N> src{}; for (size_t i = 0; i < N; ++i) src[i] = st.p50[i] - resSub[i]; boxcar(src, sm, 4); boxcar(st.p50, fine, 1); }
        // alignment offset = median of (measured - target) over the reference band
        double offset = 0.0; {
            std::array<double, N> tmp{}; int n = 0;
            for (int i = iRefLo; i <= iRefHi; ++i) if (valid(static_cast<size_t>(i))) tmp[static_cast<size_t>(n++)] = sm[static_cast<size_t>(i)] - targetDb(fam, binFreq(static_cast<size_t>(i)), pr.style);
            if (n < 8) return;
            std::sort(tmp.begin(), tmp.begin() + n); offset = tmp[static_cast<size_t>(n / 2)];
        }
        std::array<double, N> devS{}, devF{}, tgt{};
        for (size_t i = 0; i < N; ++i) {
            tgt[i] = targetDb(fam, binFreq(i), pr.style) + offset;
            devS[i] = valid(i) ? sm[i] - tgt[i] : 0.0;
            devF[i] = valid(i) ? fine[i] - tgt[i] : 0.0;
        }
        int validInRange = 0; for (int i = iLo; i <= iHi; ++i) if (valid(static_cast<size_t>(i))) ++validInRange;
        if (validInRange < 24) return;

        // 1) rumble: energy below the useful range that sits well above the target there
        {
            double maxDev = 0.0; int jTop = -1;
            for (int i = iFloor; i < iLo; ++i) {
                if (!valid(static_cast<size_t>(i))) continue;
                if (devS[static_cast<size_t>(i)] > 3.0) { jTop = i; maxDev = std::max(maxDev, devS[static_cast<size_t>(i)]); }
            }
            if (jTop >= 0) {
                Cand k; k.c.kind = CorrectionKind::Rumble; k.type = FilterType::LowCut;
                k.c.freqHz = std::clamp(binFreq(static_cast<size_t>(jTop)) * 1.15, 18.0, std::max(24.0, fam.lo * 1.2));
                k.slopeIndex = k.c.freqHz < 30.0 ? 2 : 3; k.c.variant = k.slopeIndex; k.c.q = 1.0;
                k.c.deviationDb = maxDev; k.c.gainDb = 0.0; k.c.severity = static_cast<float>(std::clamp(maxDev / 10.0, 0.1, 1.0));
                push(k);
            }
        }
        // 2) stereo bass: too much Side energy in the sub region -> mono bass (Low Cut on the Side signal)
        {
            const double lowShare = ft.erbShare[0] + ft.erbShare[1];
            double thr = -13.0;
            if (useProfile == AnalyzeProfile::Bass || useProfile == AnalyzeProfile::Kick) thr = -9.0;
            else if (useProfile == AnalyzeProfile::SynthPad || useProfile == AnalyzeProfile::Strings) thr = -4.0;
            if (lowShare > 0.08 && ft.subSideToMidDb > thr && ft.activeSeconds > 0.5) {
                Cand k; k.c.kind = CorrectionKind::StereoBass; k.type = FilterType::LowCut; k.stereo = StereoMode::Side; k.spectral = false;
                k.c.freqHz = (useProfile == AnalyzeProfile::Bass || useProfile == AnalyzeProfile::Kick) ? 90.0 : 120.0;
                k.slopeIndex = 3; k.c.variant = 3; k.c.q = 1.0; k.c.deviationDb = ft.subSideToMidDb - thr;
                k.c.severity = static_cast<float>(std::clamp((ft.subSideToMidDb - thr) / 10.0, 0.1, 1.0));
                push(k);
            }
        }
        // 4) broad tonal imbalances (smoothed deviation from the aligned target)
        {
            const int iTonLo = std::max(iLo, static_cast<int>(std::ceil(freqToBin(fam.lo * 1.3)))); int i = iTonLo; int taken = 0; const double on = fam.tolerance, off = fam.tolerance * 0.6;
            while (i <= iHi && taken < 5) {
                const size_t u = static_cast<size_t>(i);
                if (!valid(u) || std::abs(devS[u]) < on) { ++i; continue; }
                const double sign = devS[u] > 0.0 ? 1.0 : -1.0; int j = i; double peak = 0.0; int pb = i;
                while (j <= iHi && valid(static_cast<size_t>(j)) && devS[static_cast<size_t>(j)] * sign > off) { if (std::abs(devS[static_cast<size_t>(j)]) > peak) { peak = std::abs(devS[static_cast<size_t>(j)]); pb = j; } ++j; }
                const int width = j - i;
                if (width >= 5 && peak >= on + (pr.unclear ? 1.5 : 0.0) && !(pr.unclear && sign < 0.0)) {   // unclear source: only strong, cut-type corrections
                    const double bw = width * octPerBin();
                    Cand k; k.c.kind = CorrectionKind::Tonal; k.c.deviationDb = sign * peak;
                    const bool atTop = j >= iHi - 2 && bw >= 0.9;
                    const bool atBottom = i <= iTonLo + 1 && bw >= 0.9 && fam.lo > 60.0;
                    double g = -0.7 * sign * peak; g = sign > 0.0 ? std::max(g, -capCut) : std::min(0.5 * peak, capBoost); g *= gentle;
                    if (sign < 0.0 && (bw < 0.45 || peak > 14.0)) g = 0.0;   // never boost a narrow gap or a hole where the source simply has no content
                    if (std::abs(g) >= 0.8) {
                        if (atTop) { k.type = FilterType::HighShelf; k.c.freqHz = binFreq(static_cast<size_t>(i)) * 1.25; k.c.q = 0.72; k.slopeIndex = 1; }
                        else if (atBottom) { k.type = FilterType::LowShelf; k.c.freqHz = binFreq(static_cast<size_t>(j - 1)) * 0.8; k.c.q = 0.72; k.slopeIndex = 1; }
                        else { k.type = FilterType::Bell; k.c.freqHz = binFreq(static_cast<size_t>(pb)); k.c.q = std::clamp(qFromBandwidth(bw), 0.5, 3.0); }
                        k.c.gainDb = g; setStreamGains(k, g, wTs[static_cast<size_t>(pb)]);
                        k.c.severity = static_cast<float>(std::clamp(peak / 8.0, 0.1, 1.0));
                        push(k); ++taken;
                    }
                }
                i = std::max(j, i + 1);
            }
        }
        // 5) transient / tonal balance and 6) dynamics (time-domain features; skipped on a limited master or an unclear source)
        if (!pr.mastered && !pr.unclear && ft.activeSeconds > 1.0) {
            const double dev = ft.ttRatioOverallDb - expectedTT(useProfile);
            if (std::abs(dev) > 5.0) {
                const double bandTT[3] = { ft.ttRatioLowDb, ft.ttRatioMidDb, ft.ttRatioHighDb };
                int pickBand = 0; for (int b = 1; b < 3; ++b) if (bandTT[b] > bandTT[pickBand]) pickBand = b;
                static constexpr double kF[3] = { 90.0, 900.0, 6000.0 }, kQ[3] = { 0.6, 0.5, 0.5 };
                Cand k; k.c.kind = CorrectionKind::TransientBalance; k.type = FilterType::Bell; k.spectral = false;
                k.c.freqHz = kF[pickBand]; k.c.q = kQ[pickBand];
                const double g = dev > 0.0 ? -std::clamp(0.3 * (std::abs(dev) - 5.0) + 1.0, 1.0, 3.0) : std::clamp(0.3 * (std::abs(dev) - 5.0) + 1.0, 1.0, 2.5);
                k.c.gainDb = g; k.tGain = g; k.nGain = 0.0; k.c.variant = pickBand + (g > 0.0 ? 10 : 0); k.c.deviationDb = dev;
                k.c.severity = static_cast<float>(std::clamp(std::abs(dev) / 12.0, 0.1, 1.0));
                push(k);
            }
            const double cdev = ft.crestFactorDb - expectedCrest(useProfile);
            if (std::abs(cdev) > 4.5) {
                // centre = where the level fluctuates most over time
                double best = -1.0; int bi = iLo;
                for (int i = std::max(iLo, static_cast<int>(freqToBin(80.0))); i <= std::min(iHi, static_cast<int>(freqToBin(9000.0))); ++i) {
                    const size_t u = static_cast<size_t>(i); if (!valid(u)) continue;
                    const double fl = st.p90[u] - st.p25[u]; if (fl > best) { best = fl; bi = i; }
                }
                Cand k; k.c.kind = CorrectionKind::Dynamics; k.type = FilterType::Bell; k.spectral = false; k.dyn = true;
                k.c.freqHz = binFreq(static_cast<size_t>(bi)); k.c.q = 0.9; k.dynExpand = cdev < 0.0;
                k.dynRange = k.dynExpand ? std::clamp(0.25 * (std::abs(cdev) - 4.5) + 1.5, 1.5, 3.0) : std::clamp(0.3 * (cdev - 4.5) + 2.5, 2.5, 4.5);
                k.c.gainDb = k.dynRange; k.c.variant = k.dynExpand ? 1 : 0; k.c.deviationDb = cdev;
                k.c.severity = static_cast<float>(std::clamp(std::abs(cdev) / 12.0, 0.1, 1.0));
                push(k);
            }
        }

        // ---- 4) Dynamic corrections (V2.2.1): frequencies whose level jumps far more than the rest of the spectrum (sibilance, boom on notes, harshness in loud passages).
        //         The median is fine, only the peaks (p90) stick out, so a static cut would hurt the rest of the time: a band that acts only on those peaks fits better.
        if (st.streamValid && pr.allowDynamic && !pr.mastered && !pr.unclear) {
            const int dLo = std::max(iLo, static_cast<int>(freqToBin(60.0))), dHi = std::min(iHi, static_cast<int>(freqToBin(12000.0)));
            std::array<double, N> rawT{}, rawN{}, smT{}, smN{}, tmpE{}; int ne = 0;
            for (size_t i = 0; i < N; ++i) { rawT[i] = st.tP90[i] - st.tP50[i]; rawN[i] = st.nP90[i] - st.nP50[i]; }
            boxcar(rawT, smT, 2); boxcar(rawN, smN, 2);
            for (int i = dLo; i <= dHi; ++i) if (valid(static_cast<size_t>(i))) tmpE[static_cast<size_t>(ne++)] = st.p90[static_cast<size_t>(i)] - st.p50[static_cast<size_t>(i)];
            if (ne > 40) {
                std::sort(tmpE.begin(), tmpE.begin() + ne); const double med = tmpE[static_cast<size_t>(ne / 2)];
                std::array<double, N> ex{}; std::array<int, N> strm{};
                for (int i = dLo; i <= dHi; ++i) {
                    const size_t u = static_cast<size_t>(i); if (!valid(u)) { ex[u] = -99.0; continue; }
                    const double eT = (st.tP50[u] >= st.p50[u] - 12.0) ? smT[u] - med : -99.0, eN = (st.nP50[u] >= st.p50[u] - 12.0) ? smN[u] - med : -99.0;
                    ex[u] = std::max(eT, eN); strm[u] = eT > eN ? 1 : 0;
                }
                struct Dp { int bin; double ex, bw; }; std::array<Dp, 12> dp{}; int ndp = 0;
                for (int i = dLo + 3; i <= dHi - 3 && ndp < 12; ++i) {
                    const size_t u = static_cast<size_t>(i); if (ex[u] < 4.5) continue;
                    bool isMax = true; for (int d = -3; d <= 3; ++d) if (d != 0 && ex[static_cast<size_t>(i + d)] > ex[u]) { isMax = false; break; }
                    if (!isMax) continue;
                    int l = i, r = i; while (l > dLo && ex[static_cast<size_t>(l - 1)] >= 0.5 * ex[u]) --l; while (r < dHi && ex[static_cast<size_t>(r + 1)] >= 0.5 * ex[u]) ++r;
                    dp[static_cast<size_t>(ndp++)] = { i, ex[u], static_cast<double>(r - l + 1) * octPerBin() };
                }
                std::sort(dp.begin(), dp.begin() + ndp, [](const Dp& a, const Dp& b) { return a.ex > b.ex; });
                int taken = 0; double takenF[2] = { 0.0, 0.0 };
                for (int a = 0; a < ndp && taken < 2; ++a) {
                    const double f = binFreq(static_cast<size_t>(dp[static_cast<size_t>(a)].bin));
                    bool clash = false;
                    for (int t = 0; t < taken; ++t) if (std::abs(std::log2(f / takenF[t])) < 0.5) clash = true;
                    for (int c = 0; c < nc; ++c) { const Cand& o = cands[static_cast<size_t>(c)]; if (o.spectral && o.type != FilterType::LowCut && std::abs(std::log2(f / o.c.freqHz)) < 0.4) clash = true; }   // a static correction already covers it
                    if (clash) continue;
                    takenF[taken++] = f;
                    Cand k; k.c.kind = CorrectionKind::Dynamic; k.type = FilterType::Bell; k.spectral = false; k.dynamicBand = true;
                    k.dynStream = strm[static_cast<size_t>(dp[static_cast<size_t>(a)].bin)];
                    k.c.freqHz = f; k.c.q = std::clamp(qFromBandwidth(dp[static_cast<size_t>(a)].bw), 1.0, 6.0);
                    k.dynRange = std::clamp(0.6 * dp[static_cast<size_t>(a)].ex, 1.5, 6.0);
                    dynTimes(f, k.dynAttack, k.dynRelease);
                    k.c.gainDb = -k.dynRange; k.c.deviationDb = dp[static_cast<size_t>(a)].ex; k.c.variant = k.dynStream; k.c.attackMs = k.dynAttack; k.c.releaseMs = k.dynRelease;
                    k.c.severity = static_cast<float>(std::clamp(dp[static_cast<size_t>(a)].ex / 12.0, 0.1, 1.0));
                    push(k);
                }
            }
        }

        // ---- verification: spectral corrections are kept only if they bring the curve closer to the target ----
        std::array<double, N> resid = devF;       // working residual (fine curve)
        auto errorOf = [&](const std::array<double, N>& r) { double s = 0.0; int n = 0; for (int i = iFloor; i <= iHi; ++i) { if (!valid(static_cast<size_t>(i))) continue; double v = r[static_cast<size_t>(i)]; if (i < iLo) v = std::max(0.0, v); s += v * v; ++n; } return n > 0 ? s / n : 0.0; };
        const double e0 = errorOf(resid);
        std::array<int, 24> order{}; for (int i = 0; i < nc; ++i) order[static_cast<size_t>(i)] = i;
        std::sort(order.begin(), order.begin() + nc, [&](int a, int b) { return cands[static_cast<size_t>(a)].c.severity > cands[static_cast<size_t>(b)].c.severity; });
        int used = 0;
        for (int oi = 0; oi < nc && used < kPlanBands; ++oi) {
            Cand& k = cands[static_cast<size_t>(order[static_cast<size_t>(oi)])];
            if (k.spectral) {
                std::array<double, N> trial = resid;
                for (size_t i = 0; i < N; ++i) if (valid(i)) trial[i] += responseDb(k, binFreq(i), wTs[i]);
                if (errorOf(trial) < errorOf(resid) - 0.02) { resid = trial; k.accepted = true; }
            } else k.accepted = true;
            if (k.accepted) ++used;
        }
        sol.deviationBeforeDb = std::sqrt(e0); sol.deviationAfterDb = std::sqrt(errorOf(resid));

        // ---- band assignment: accepted corrections sorted by frequency (Low Cuts first) ----
        std::array<int, 24> acc{}; int na = 0;
        for (int i = 0; i < nc; ++i) if (cands[static_cast<size_t>(i)].accepted) acc[static_cast<size_t>(na++)] = i;
        std::sort(acc.begin(), acc.begin() + na, [&](int a, int b) { return cands[static_cast<size_t>(a)].c.freqHz < cands[static_cast<size_t>(b)].c.freqHz; });
        for (int a = 0; a < na && a < kPlanBands; ++a) {
            Cand& k = cands[static_cast<size_t>(acc[static_cast<size_t>(a)])];
            k.c.bandIndex = a; k.c.enabled = true;
            sol.corrections[static_cast<size_t>(a)] = k.c;
            AnalyzedBandPlan& b = sol.bands[static_cast<size_t>(a)];
            b = AnalyzedBandPlan{}; b.bandIndex = a; b.enabled = true; b.type = k.type; b.freqHz = k.c.freqHz; b.q = k.c.q; b.slopeIndex = k.slopeIndex;
            b.baseTransGainDb = k.tGain; b.baseTonalGainDb = k.nGain; b.stereoMode = k.stereo; b.correctionId = a;
            if (k.dynamicBand) {   // Dynamic correction: no static gain, one stream compresses above its slow average level (Auto threshold)
                if (k.dynStream == 1) { b.dynTransEnabled = true; b.dynTransMode = DynamicsMode::Compress; b.baseDynTransRangeDb = k.dynRange; b.dynTransRatio = 3.0; b.dynTransThreshAuto = true; b.dynTransAttackMs = k.dynAttack; b.dynTransReleaseMs = k.dynRelease; }
                else { b.dynTonalEnabled = true; b.dynTonalMode = DynamicsMode::Compress; b.baseDynTonalRangeDb = k.dynRange; b.dynTonalRatio = 3.0; b.dynTonalThreshAuto = true; b.dynTonalAttackMs = k.dynAttack; b.dynTonalReleaseMs = k.dynRelease; }
            }
            if (k.dyn) {
                b.dynTransEnabled = true; b.dynTransMode = k.dynExpand ? DynamicsMode::Expand : DynamicsMode::Compress;
                b.baseDynTransRangeDb = k.dynRange; b.dynTransThreshDb = -20.0; b.dynTransRatio = k.dynExpand ? 2.0 : 2.5;
            }
            sol.correctionCount = a + 1;
        }
        // ---- curves for the graph (aligned to the target) ----
        for (int p = 0; p < kCurvePoints; ++p) {
            const double f = sol.curveFreq[p]; const double fb = std::clamp(freqToBin(f), 0.0, 255.0);
            const size_t i0 = static_cast<size_t>(std::floor(fb)), i1 = std::min<size_t>(N - 1, i0 + 1); const double t = fb - std::floor(fb);
            const double meas = (sm[i0] + (sm[i1] - sm[i0]) * t) - offset;
            const double w = wTs[i0] + (wTs[i1] - wTs[i0]) * t;
            double after = meas;
            for (int a = 0; a < na && a < kPlanBands; ++a) { const Cand& k = cands[static_cast<size_t>(acc[static_cast<size_t>(a)])]; if (k.c.kind != CorrectionKind::StereoBass && (k.spectral || k.type == FilterType::LowCut)) after += responseDb(k, f, w); }
            const bool ok = st.p50[i0] > -64.0;
            sol.curveMeasured[static_cast<size_t>(p)] = static_cast<float>(std::clamp(ok ? meas : -20.0, -24.0, 24.0));
            sol.curveTarget[static_cast<size_t>(p)] = static_cast<float>(std::clamp(targetDb(fam, f, pr.style), -24.0, 24.0));
            sol.curveAfter[static_cast<size_t>(p)] = static_cast<float>(std::clamp(ok ? after : -20.0, -24.0, 24.0));
        }
    }

private:
    static void dynTimes(double f, double& att, double& rel) noexcept {   // detector times by zone: slow for bass notes, fast for sibilance
        if (f < 150.0) { att = 10.0; rel = 150.0; } else if (f < 700.0) { att = 8.0; rel = 120.0; } else if (f < 3000.0) { att = 4.0; rel = 90.0; } else { att = 1.0; rel = 60.0; }
    }
    static void setStreamGains(Cand& k, double g, double wT) noexcept {
        k.tGain = g; k.nGain = g;
        if (wT < 0.2) k.tGain = 0.4 * g; else if (wT > 0.8) k.nGain = 0.4 * g;
    }
};

} // namespace fidiu
