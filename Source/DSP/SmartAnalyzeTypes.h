#pragma once
#include "BandCount.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include "DynamicSplitBand.h"
#include "StructuralSplitter.h"

namespace fidiu {

enum class AnalyzeProfile : int {
    AutoDetect = 0,
    FullMixMaster,
    DrumsBus,
    Kick,
    Snare,
    Clap,
    HatsCymbals,
    Percussion,
    Bass,
    Vocals,
    AcousticGuitar,
    DistortedGuitar,
    Piano,
    SynthLead,
    SynthPad,
    Strings,
    BrassWoodwinds,
    Count
};

static constexpr int kNumAnalyzeProfiles = static_cast<int>(AnalyzeProfile::Count);

inline const char* getAnalyzeProfileName(AnalyzeProfile profile, bool romanian) noexcept {
    static constexpr const char* kNamesEn[kNumAnalyzeProfiles] = {
        "Auto Detect",
        "Full mix (master bus)",
        "Drums Bus",
        "Kick",
        "Snare",
        "Clap",
        "Hats / Cymbals",
        "Percussion",
        "Bass",
        "Vocals",
        "Acoustic Guitar",
        "Distorted Guitar",
        "Piano",
        "Synth Lead",
        "Synth Pad",
        "Strings",
        "Brass / Woodwinds"
    };
    static constexpr const char* kNamesRo[kNumAnalyzeProfiles] = {
        "Detectare Automată",
        "Full mix (bus master)",
        "Bus Tobe (Drums)",
        "Kick",
        "Snare",
        "Clap",
        "Cinele / Hi-Hats",
        "Percuție",
        "Bas (Bass)",
        "Voce (Vocals)",
        "Chitară Acustică",
        "Chitară Distorsionată",
        "Pian",
        "Synth Lead",
        "Synth Pad",
        "Coarde (Strings)",
        "Suflători (Brass/Winds)"
    };
    const int idx = std::clamp(static_cast<int>(profile), 0, kNumAnalyzeProfiles - 1);
    return romanian ? kNamesRo[idx] : kNamesEn[idx];
}

// Time-domain features measured on the audio thread while capturing (ported from V1): Transient/Tonal energy ratios in 3 bands,
// crest factor, 0-5 ms attack steepness, 6-zone ERB energy shares, spectral centroid / roll-off and stereo Side/Mid ratios.
struct AnalyzeFeatures {
    double activeSeconds = 0.0;
    double ttRatioLowDb = 0.0, ttRatioMidDb = 0.0, ttRatioHighDb = 0.0, ttRatioOverallDb = 0.0;   // 20-200 Hz / 200 Hz-2.5 kHz / 2.5-20 kHz
    double crestFactorDb = 10.0;
    double attackSlope = 0.2;                 // 0..1
    double spectralCentroidHz = 1200.0;
    double spectralRolloff85Hz = 6500.0;
    std::array<double, 6> erbShare{};         // Sub, Low, LowMid, Mid, Presence, Air (sums to 1)
    std::array<double, 6> erbDb{};
    double subSideToMidDb = -24.0;            // < 110 Hz
    double broadSideToMidDb = -12.0;
    double peakDb = -6.0;                     // highest sample peak while capturing (dBFS)
    double fluxDb = 2.5;                      // mean frame-to-frame spectral change (dB), set from the spectrum frames
    double peakinessDb = 3.0;                 // mean height of narrow spectral peaks over their surroundings (dB), from the spectrum frames
};


// V2.2.0: what Smart Analyze found, one entry per correction (shown as a list with on/off switches).
enum class CorrectionKind : int { Rumble = 0, StereoBass, Resonance, Tonal, TransientBalance, Dynamics, Dynamic };   // Dynamic (V2.2.1): a band that only acts when the level of that frequency jumps (sibilance, boom, harshness)
static constexpr int kPlanBands = 12;              // Smart Analyze may use bands 1..12
static constexpr int kCurvePoints = 64;            // graph resolution (20 Hz .. 20 kHz, log spaced)

struct AnalyzeCorrection {
    CorrectionKind kind = CorrectionKind::Tonal;
    int bandIndex = 0;
    double freqHz = 1000.0;
    double gainDb = 0.0;                           // main number: EQ gain (Tonal / Resonance), balance gain, or dynamics range
    double deviationDb = 0.0;                      // how far the measurement sat from the target (Tonal / Resonance)
    double q = 1.0;
    float severity = 0.0f;                         // 0..1
    bool enabled = true;
    int variant = 0;                               // Rumble: slope idx | Balance: 0 low,1 mid,2 high (+10 = transient up) | Dynamics: 0 compress,1 expand | Dynamic: 0 Tonal stream, 1 Transient stream
    double attackMs = 0.0, releaseMs = 0.0;        // Dynamic: detector times (0 = Auto)
};

struct SourceCandidate { AnalyzeProfile profile = AnalyzeProfile::FullMixMaster; int pct = 0; };

enum class AnalyzeStyle : int { Neutral = 0, Bright, Warm };
enum class AnalyzeMode : int { Rapid = 0, Normal, Deep };

struct AnalyzedBandPlan {
    int bandIndex = 0;
    bool enabled = false;
    FilterType type = FilterType::Bell;
    double freqHz = 1000.0;
    double q = 1.2;
    int slopeIndex = 1;
    double baseTransGainDb = 0.0;
    double baseTonalGainDb = 0.0;
    StereoMode stereoMode = StereoMode::Stereo;
    bool separateTonalStereo = false;
    StereoMode tonalStereoMode = StereoMode::Stereo;
    bool dynTransEnabled = false;
    DynamicsMode dynTransMode = DynamicsMode::Compress;
    double baseDynTransRangeDb = 0.0;
    double dynTransThreshDb = -18.0;
    double dynTransRatio = 2.5;
    bool dynTonalEnabled = false;
    DynamicsMode dynTonalMode = DynamicsMode::Compress;
    double baseDynTonalRangeDb = 0.0;
    double dynTonalThreshDb = -18.0;
    double dynTonalRatio = 2.5;
    bool dynTransThreshAuto = false, dynTonalThreshAuto = false;   // Auto threshold (rides the slow average level of the band): used by Dynamic corrections
    double dynTransAttackMs = 0.0, dynTransReleaseMs = 0.0, dynTonalAttackMs = 0.0, dynTonalReleaseMs = 0.0;   // 0 = Auto
    SidechainScope scScope = SidechainScope::InBand;
    SidechainSource scSource = SidechainSource::Split;
    int correctionId = -1;                    // index into AnalyzeSolution::corrections (-1 = not tied to a correction)
};

struct AnalyzeSolution {
    bool valid = false;
    AnalyzeProfile appliedProfile = AnalyzeProfile::FullMixMaster;
    int confidencePct = 85;
    SourceType recommendedSourceType = SourceType::Master;
    float recommendedSeparation = 55.0f;
    float recommendedDecayMs = 45.0f;
    float recommendedSensitivityDb = 0.0f;
    std::array<AnalyzedBandPlan, kNumBands> bands{};
    // V2.2.0 additions
    bool unclearSource = false;                    // detection below 70 %: neutral target, gentler corrections
    bool monoSource = false;                       // V2.2.1: the input is (nearly) mono: Side is 30 dB or more below Mid over the whole spectrum -> the Widening presets fit
    bool mastered = false;                         // full mix that looks like a limited master (low crest, peaks near 0 dBFS)
    int style = 0;                                 // AnalyzeStyle used
    int correctionCount = 0;
    std::array<AnalyzeCorrection, kPlanBands> corrections{};
    std::array<SourceCandidate, 3> candidates{};
    double deviationBeforeDb = 0.0, deviationAfterDb = 0.0;   // RMS distance to the target over the useful range
    std::array<float, kCurvePoints> curveMeasured{}, curveTarget{}, curveAfter{};   // dB, aligned to the target
    float curveFreq[kCurvePoints]{};
};

struct PeerAnalyzeSnapshot {
    uint64_t instanceId = 0;
    AnalyzeProfile role = AnalyzeProfile::FullMixMaster;
    bool hasSpectrum = false;
    std::array<float, 256> combinedDb{};
    std::array<float, 256> tonalDb{};
};

struct PeerUnmaskInstruction {
    uint64_t targetInstanceId = 0;
    AnalyzedBandPlan bandPlan{};
};

} // namespace fidiu
