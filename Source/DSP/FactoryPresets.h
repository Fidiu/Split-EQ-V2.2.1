#pragma once
#include <array>
#include <string>
#include <vector>
#include "BandCount.h"
#include "DynamicSplitBand.h"
#include "StructuralSplitter.h"

namespace fidiu {

struct FactoryPresetEntry {
    std::string name;
    std::string category;
    SourceType sourceType;
    float separation;
    float decayMs;
    float sensitivity;
    bool globalPost;
    bool globalTransOn;
    bool globalTonalOn;
    std::array<BandSpec, kNumBands> bands;
};

// Bands 9..24: OFF + flat, logarithmically spread (a brace list with 8 entries leaves the rest zeroed, so fill them).
inline void fillExtraBands(std::array<BandSpec, kNumBands>& b) noexcept {
    static constexpr double kF[kNumBands - kLegacyBands] = {
        40.0, 90.0, 150.0, 200.0, 340.0, 500.0, 700.0, 1000.0, 1800.0, 2200.0, 3200.0, 4500.0, 7000.0, 8500.0, 12000.0, 16000.0 };
    for (int i = kLegacyBands; i < kNumBands; ++i)
        b[(size_t) i] = { i + 1, false, FilterType::Bell, kF[i - kLegacyBands], 1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 };
}

inline const std::vector<FactoryPresetEntry>& getFactoryPresets() {
    static const std::vector<FactoryPresetEntry> presets = [] {
        std::vector<FactoryPresetEntry> list;
        list.reserve(300);

        // Index 0: Default — 100% transparent unity pass-through (Input == Output)
        {
            FactoryPresetEntry def;
            def.name = "Default";
            def.category = "Default";
            def.sourceType = SourceType::Master;
            def.separation = 50.0f;
            def.decayMs = 45.0f;
            def.sensitivity = 0.0f;
            def.globalPost = true;
            def.globalTransOn = false;
            def.globalTonalOn = false;
            def.bands = {{
                { 1, false, FilterType::LowShelf,  65.0,    1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 2, false, FilterType::Bell,      220.0,   1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 3, false, FilterType::Bell,      720.0,   1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 4, false, FilterType::Bell,      2400.0,  1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 5, false, FilterType::Bell,      8200.0,  1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 6, false, FilterType::HighShelf, 12500.0, 1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 7, false, FilterType::Bell,      140.0,   1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
                { 8, false, FilterType::Bell,      4600.0,  1.0, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 },
            }};
            fillExtraBands(def.bands);
            list.push_back(std::move(def));
        }

        // ---- V2.1.0 library: every preset is authored (see docs/PRESETS-V2.1.0.md): per genre Master x3 + Mix Bus x3 + the instruments that matter in that genre,
        // plus 808, Fix and Spoken Voice. Q below is the DISPLAYED Q (the knob); the loader converts it to the true Q (/ sqrt 2). Dynamics: streams 1 Transient, 2 Tonal, 3 both.
        struct BRow { FilterType type; double f, q, tg, ng; StereoMode st; double w; int slope; int dynStreams; bool expand; double thr, ratio, rng; int scSource, scScope;
                      double pan = 0.0; bool sepTonal = false; StereoMode tonalSt = StereoMode::Stereo; double tonalPan = 0.0, tonalW = 100.0; };   // V2.2.1: Pan and a separate Tonal stereo setting (Widening presets)
        struct PRow { const char* name; const char* cat; int src; float sep, dec, sens; std::vector<BRow> bands; };
        static const std::vector<PRow> rows = {
        { "EDM - Master - Transparent", "EDM", 0, 40.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0.3, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.6, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Master - Glue", "EDM", 0, 53.0f, 41.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0.18, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 0.64, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.48, 0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Master - Modern Bright", "EDM", 0, 57.0f, 39.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4800, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.9, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Master - Transparent", "Techno & Bass", 0, 37.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 48, 1, 0.2, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 0.9, 0.7, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.4, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Master - Glue", "Techno & Bass", 0, 50.0f, 46.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 48, 1, 0.12, 0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.1, 0, -0.5, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 2500, 0.9, 0.56, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.32, 0.54, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Master - Modern Bright", "Techno & Bass", 0, 54.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 0.9, 1.05, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3750, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.6, 0.84, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Master - Transparent", "Drum & Bass", 0, 43.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1, 0.3, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.8, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Master - Glue", "Drum & Bass", 0, 56.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1, 0.18, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -0.5, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.64, 0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Master - Modern Bright", "Drum & Bass", 0, 60.0f, 32.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5250, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.2, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Master - Transparent", "Dubstep & Future Bass", 0, 40.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 45, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.6, 0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Master - Glue", "Dubstep & Future Bass", 0, 53.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 45, 1, 0, 0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.1, 0, -0.6, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.48, 0.24, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.08, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Master - Modern Bright", "Dubstep & Future Bass", 0, 57.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.9, 0.36, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4200, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.68, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Master - Transparent", "Trance", 0, 37.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0.2, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0.6, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.5, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Master - Glue", "Trance", 0, 50.0f, 46.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0.12, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0.48, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.4, 1.08, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Master - Modern Bright", "Trance", 0, 54.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0.9, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6000, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.75, 1.68, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Master - Transparent", "Afro & Amapiano", 0, 43.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2200, 0.9, 0.6, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.5, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Master - Glue", "Afro & Amapiano", 0, 56.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 2200, 0.9, 0.48, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.4, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Master - Modern Bright", "Afro & Amapiano", 0, 60.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2200, 0.9, 0.9, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3300, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.75, 1.12, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Master - Transparent", "Hip-Hop & Trap", 0, 45.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 45, 1, 0.3, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.8, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Master - Glue", "Hip-Hop & Trap", 0, 58.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 45, 1, 0.18, 0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.6, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.64, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Master - Modern Bright", "Hip-Hop & Trap", 0, 62.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.2, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1.12, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Master - Transparent", "R&B & Soul", 0, 35.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.3, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Master - Glue", "R&B & Soul", 0, 48.0f, 51.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.3, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.24, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Master - Modern Bright", "R&B & Soul", 0, 52.0f, 49.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.45, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Master - Transparent", "Pop", 0, 39.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0.8, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.6, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Master - Glue", "Pop", 0, 52.0f, 41.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0.64, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.48, 1.08, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Master - Modern Bright", "Pop", 0, 56.0f, 39.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5250, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.9, 1.68, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Master - Transparent", "Reggaeton & Latin", 0, 43.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.4, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Master - Glue", "Reggaeton & Latin", 0, 56.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.8, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.32, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Master - Modern Bright", "Reggaeton & Latin", 0, 60.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.5, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.6, 1.12, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Master - Transparent", "Rock & Metal", 0, 35.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0.8, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.4, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Master - Glue", "Rock & Metal", 0, 48.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -0.5, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0.64, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.32, 0.54, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Master - Modern Bright", "Rock & Metal", 0, 52.0f, 32.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5250, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.6, 0.84, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Master - Transparent", "Acoustic & Jazz", 0, 30.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1, 0, 0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Master - Glue", "Acoustic & Jazz", 0, 43.0f, 56.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1, 0, 0.24, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -0.25, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Master - Modern Bright", "Acoustic & Jazz", 0, 47.0f, 54.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.12, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Master - Transparent", "Lo-fi & Chill", 0, 33.0f, 65.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0.2, 0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 0.9, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Master - Glue", "Lo-fi & Chill", 0, 46.0f, 61.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0.12, 0.24, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.25, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 2000, 0.9, 0, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, -0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Master - Modern Bright", "Lo-fi & Chill", 0, 50.0f, 59.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 0.9, 0, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, -1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Master - Transparent", "Synthwave", 0, 40.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.4, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Master - Glue", "Synthwave", 0, 53.0f, 51.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.64, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.32, 0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Master - Modern Bright", "Synthwave", 0, 57.0f, 49.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.6, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Master - Transparent", "Cinematic", 0, 25.0f, 80.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 40, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.9, 0, -0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Master - Glue", "Cinematic", 0, 38.0f, 76.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 40, 1, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.9, 0, -0.2, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Master - Modern Bright", "Cinematic", 0, 42.0f, 74.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.9, 0, -0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.12, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Master - Transparent", "Romanian Music", 0, 33.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 0.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.5, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Master - Glue", "Romanian Music", 0, 46.0f, 51.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowShelf, 110, 1, 0, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 0.32, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.4, StereoMode::Stereo, 100, 1, 2, false, -26, 2, 2.2, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.4, 0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Master - Modern Bright", "Romanian Music", 0, 50.0f, 49.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.75, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4200, 1.6, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 2.5, 2, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.12, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Mix Bus - Subtle", "EDM", 0, 54.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 21, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 1.44, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 1.28, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.14, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Mix Bus - Punchy", "EDM", 0, 68.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 21, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.2, 2.7, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2720, 1, 2.36, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 8320, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.24, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Mix Bus - Wide", "EDM", 0, 62.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 21, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 1.08, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Mix Bus - Subtle", "Techno & Bass", 0, 52.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1.1, 1.12, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.1, 0, -1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 0.9, 1.12, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.86, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Mix Bus - Punchy", "Techno & Bass", 0, 66.0f, 32.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1.2, 2.1, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2125, 1, 2.14, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.96, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Mix Bus - Wide", "Techno & Bass", 0, 60.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1.1, 0.84, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.1, 0, -1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Mix Bus - Subtle", "Drum & Bass", 0, 58.0f, 32.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 1.28, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.6, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.42, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Mix Bus - Punchy", "Drum & Bass", 0, 72.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.2, 2.4, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.4, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2975, 1, 2.8, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 9100, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.52, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Mix Bus - Wide", "Drum & Bass", 0, 66.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 0.96, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Mix Bus - Subtle", "Dubstep & Future Bass", 0, 50.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1.1, 0.8, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.1, 0, -2.16, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.96, 0.36, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.3, 1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Mix Bus - Punchy", "Dubstep & Future Bass", 0, 64.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1.2, 1.5, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2380, 1, 1.92, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7280, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.4, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Mix Bus - Wide", "Dubstep & Future Bass", 0, 58.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1.1, 0.6, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.1, 0, -1.92, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Mix Bus - Subtle", "Trance", 0, 52.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 1.28, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0.96, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1, 1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Mix Bus - Punchy", "Trance", 0, 66.0f, 30.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.2, 2.4, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 3400, 1, 1.92, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 10400, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.1, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Mix Bus - Wide", "Trance", 0, 60.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 0.96, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Mix Bus - Subtle", "Afro & Amapiano", 0, 52.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 20, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.1, 1.12, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2200, 0.9, 0.96, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Mix Bus - Punchy", "Afro & Amapiano", 0, 66.0f, 30.0f, 0.0f, {
            { FilterType::LowCut, 20, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.2, 2.1, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 1870, 1, 1.92, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5720, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.1, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Mix Bus - Wide", "Afro & Amapiano", 0, 60.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 20, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.1, 0.84, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Mix Bus - Subtle", "Hip-Hop & Trap", 0, 54.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 1.2, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -2.16, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.28, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.3, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Mix Bus - Punchy", "Hip-Hop & Trap", 0, 68.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.2, 2.25, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2550, 1, 2.36, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7800, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.4, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Mix Bus - Wide", "Hip-Hop & Trap", 0, 62.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 18, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 0.9, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.92, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Mix Bus - Subtle", "R&B & Soul", 0, 46.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1.1, 0.8, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -1.08, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.48, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.3, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Mix Bus - Punchy", "R&B & Soul", 0, 60.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1.2, 1.5, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2550, 1, 1.26, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7800, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.4, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Mix Bus - Wide", "R&B & Soul", 0, 54.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1.1, 0.6, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Mix Bus - Subtle", "Pop", 0, 50.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1.1, 0.96, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.28, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.14, 1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Mix Bus - Punchy", "Pop", 0, 64.0f, 32.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1.2, 1.8, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2975, 1, 2.36, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 9100, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.24, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Mix Bus - Wide", "Pop", 0, 58.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1.1, 0.72, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Mix Bus - Subtle", "Reggaeton & Latin", 0, 54.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 21, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 1.28, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.6, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.86, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Mix Bus - Punchy", "Reggaeton & Latin", 0, 68.0f, 26.0f, 0.0f, {
            { FilterType::LowCut, 21, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.2, 2.4, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2550, 1, 2.8, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7800, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.96, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Mix Bus - Wide", "Reggaeton & Latin", 0, 62.0f, 32.0f, 0.0f, {
            { FilterType::LowCut, 21, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 0.96, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Mix Bus - Subtle", "Rock & Metal", 0, 48.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.1, 1.28, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.28, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.86, 0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Mix Bus - Punchy", "Rock & Metal", 0, 62.0f, 24.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.2, 2.4, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2975, 1, 2.36, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 9100, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.96, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Mix Bus - Wide", "Rock & Metal", 0, 56.0f, 30.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.1, 0.96, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Mix Bus - Subtle", "Acoustic & Jazz", 0, 40.0f, 54.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 100, 1.1, 0.64, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.3, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Mix Bus - Punchy", "Acoustic & Jazz", 0, 54.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 100, 1.2, 1.2, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.1, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2550, 1, 0.6, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7800, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.4, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Mix Bus - Wide", "Acoustic & Jazz", 0, 48.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 100, 1.1, 0.48, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Mix Bus - Subtle", "Lo-fi & Chill", 0, 44.0f, 62.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1.1, 0.8, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.9, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 0.9, 0, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.3, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Mix Bus - Punchy", "Lo-fi & Chill", 0, 58.0f, 52.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1.2, 1.5, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 1700, 1, 0.6, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5200, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.4, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Mix Bus - Wide", "Lo-fi & Chill", 0, 52.0f, 58.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1.1, 0.6, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Mix Bus - Subtle", "Synthwave", 0, 50.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 1.12, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.28, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.86, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Mix Bus - Punchy", "Synthwave", 0, 64.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.2, 2.1, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.3, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2550, 1, 2.36, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7800, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0.96, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Mix Bus - Wide", "Synthwave", 0, 58.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 0.84, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Mix Bus - Subtle", "Cinematic", 0, 36.0f, 74.0f, 0.0f, {
            { FilterType::LowCut, 20, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.1, 0.48, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.9, 0, -0.72, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 0.48, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.3, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Mix Bus - Punchy", "Cinematic", 0, 50.0f, 64.0f, 0.0f, {
            { FilterType::LowCut, 20, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.2, 0.9, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.1, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2550, 1, 0.6, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7800, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0.4, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Mix Bus - Wide", "Cinematic", 0, 44.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 20, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.1, 0.36, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.9, 0, -0.64, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Mix Bus - Subtle", "Romanian Music", 0, 42.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.1, 0.8, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -1.44, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 0.9, 0.8, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.3, 0.96, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Mix Bus - Punchy", "Romanian Music", 0, 56.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.2, 1.5, -0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -22, 2.5, 3, 1, 1 },
            { FilterType::Bell, 2380, 1, 1.7, -0.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7280, 1.2, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.4, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Mix Bus - Wide", "Romanian Music", 0, 50.0f, 46.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.1, 0.6, 0.4, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -1.28, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2600, 0.9, 0.8, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Kick - Four on the Floor", "EDM", 1, 80.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.2, 0.5, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Clap & Snare", "EDM", 1, 78.0f, 24.0f, 0.0f, {
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.2, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 700, 2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3800, 0.9, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Hats & Percussion", "EDM", 6, 85.0f, 16.0f, 0.0f, {
            { FilterType::LowCut, 500, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 2, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Offbeat Bass", "EDM", 3, 70.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 180, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1.2, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 8000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Pluck & Lead", "EDM", 9, 75.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 1.5, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Pad & Atmosphere", "EDM", 10, 52.0f, 90.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1500, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0, 1.2, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "EDM - Vocal Topline", "EDM", 2, 62.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 1.2, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Kick - Rumble", "Techno & Bass", 1, 78.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 48, 1, 0.5, 2.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 0.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Kick - Hard Techno", "Techno & Bass", 1, 84.0f, 20.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.2, 0.5, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 3, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Reese Bass", "Techno & Bass", 3, 62.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1, 0.5, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2200, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Sub Bass", "Techno & Bass", 3, 58.0f, 80.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 4, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 45, 0.9, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 140, 1.3, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 500, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Percussion Loop", "Techno & Bass", 6, 82.0f, 18.0f, 0.0f, {
            { FilterType::LowCut, 250, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 1, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Stab & Chord", "Techno & Bass", 9, 72.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 180, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2200, 1, 1.2, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0.8, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Techno & Bass - Atmosphere", "Techno & Bass", 10, 50.0f, 100.0f, 0.0f, {
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 0.9, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1200, 0.8, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Kick", "Drum & Bass", 1, 80.0f, 20.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.2, 0.5, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Snare - Punchy", "Drum & Bass", 1, 82.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 160, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.2, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 650, 2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4200, 0.9, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Breakbeat Bus", "Drum & Bass", 1, 74.0f, 26.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1.1, 1.5, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 2, false, -24, 2.5, 2.5, 1, 1 },
            { FilterType::Bell, 3800, 0.9, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Reese Bass", "Drum & Bass", 3, 60.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1000, 1, 0.6, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 10000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Sub", "Drum & Bass", 3, 56.0f, 80.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 4, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 48, 0.9, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 150, 1.3, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 400, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Neuro Bass", "Drum & Bass", 3, 66.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1400, 1.2, 0.8, 1.5, StereoMode::Stereo, 100, 1, 2, false, -26, 3, 3, 1, 1 },
            { FilterType::Bell, 3800, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 12000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Drum & Bass - Pad & Atmosphere", "Drum & Bass", 10, 50.0f, 95.0f, 0.0f, {
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 0.9, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1300, 0.8, 0, 0.7, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3800, 0.9, 0, 1.3, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Growl Bass", "Dubstep & Future Bass", 3, 62.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1100, 1.1, 1, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 2, false, -24, 3, 3, 1, 1 },
            { FilterType::HighCut, 13000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Sub", "Dubstep & Future Bass", 3, 56.0f, 85.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 4, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 42, 0.9, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 130, 1.3, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 350, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Supersaw Lead", "Dubstep & Future Bass", 9, 68.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 180, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.2, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Vocal Chop", "Dubstep & Future Bass", 2, 66.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 1.5, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 5, 1, 1 },
            { FilterType::HighShelf, 13000, 1, 0, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Snare & Clap", "Dubstep & Future Bass", 1, 80.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 170, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 230, 1.2, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Kick", "Dubstep & Future Bass", 1, 78.0f, 24.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1.2, 0.5, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 330, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Dubstep & Future Bass - Chord & Pluck", "Dubstep & Future Bass", 10, 56.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 160, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 0.9, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1800, 0.8, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 0.9, 0, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Kick", "Trance", 1, 80.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.2, 0.5, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 310, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3300, 1, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Rolling Bass", "Trance", 3, 68.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1000, 1.2, 0.8, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 6000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Supersaw Lead", "Trance", 9, 70.0f, 36.0f, 0.0f, {
            { FilterType::LowCut, 200, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 1, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.2, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Pluck", "Trance", 9, 76.0f, 26.0f, 0.0f, {
            { FilterType::LowCut, 180, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 2, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Pad & Strings", "Trance", 10, 50.0f, 95.0f, 0.0f, {
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1600, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4200, 0.9, 0, 1.4, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Vocal", "Trance", 2, 60.0f, 52.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3400, 1, 1, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6800, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 13000, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Trance - Hats & Percussion", "Trance", 6, 84.0f, 16.0f, 0.0f, {
            { FilterType::LowCut, 600, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 2, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Log Drum", "Afro & Amapiano", 6, 76.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 50, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 95, 1.1, 0.5, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1200, 1.2, 1.5, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Kick", "Afro & Amapiano", 1, 76.0f, 26.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1.2, 0.5, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Amapiano Bass", "Afro & Amapiano", 3, 64.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 26, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 160, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1.1, 0.8, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 6000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Shaker & Percussion", "Afro & Amapiano", 6, 84.0f, 16.0f, 0.0f, {
            { FilterType::LowCut, 700, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 2, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Keys & Piano", "Afro & Amapiano", 5, 58.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.8, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Vocal", "Afro & Amapiano", 2, 60.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.2, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3.5, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Afro & Amapiano - Percussion Bus", "Afro & Amapiano", 6, 80.0f, 20.0f, 0.0f, {
            { FilterType::LowCut, 280, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 950, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 1, 1.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.4, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Kick", "Hip-Hop & Trap", 1, 80.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.2, 0.5, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 330, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Snare & Clap", "Hip-Hop & Trap", 1, 80.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 160, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.2, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 700, 2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3600, 0.9, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Hi-Hats", "Hip-Hop & Trap", 6, 86.0f, 14.0f, 0.0f, {
            { FilterType::LowCut, 600, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 2, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Rap Vocal - Lead", "Hip-Hop & Trap", 2, 62.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1.2, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6800, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 5, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Rap Vocal - Double & Ad-libs", "Hip-Hop & Trap", 2, 64.0f, 44.0f, 0.0f, {
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 1, 1.5, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 13000, 1, 0, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Sample & Keys", "Hip-Hop & Trap", 5, 58.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.5, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Hip-Hop & Trap - Drum Bus", "Hip-Hop & Trap", 1, 72.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 1.6, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 2, false, -24, 2.5, 2.5, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Lead Vocal", "R&B & Soul", 2, 56.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 85, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.2, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 0.6, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3.5, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Backing Vocals", "R&B & Soul", 2, 50.0f, 65.0f, 0.0f, {
            { FilterType::LowCut, 160, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 0.5, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Rhodes & Keys", "R&B & Soul", 5, 55.0f, 65.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.5, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Electric Bass", "R&B & Soul", 3, 64.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.4, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1.2, 0.8, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 7000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Soul Drums", "R&B & Soul", 1, 62.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1.1, 1.2, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1.2, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Synth Bass", "R&B & Soul", 3, 62.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 700, 1.2, 0.6, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 6000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "R&B & Soul - Strings & Pads", "R&B & Soul", 10, 48.0f, 90.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1400, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0, 1, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Lead Vocal", "Pop", 2, 60.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 85, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 1.2, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4.5, 1, 1 },
            { FilterType::HighShelf, 12500, 1, 0, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Backing Vocals", "Pop", 2, 52.0f, 58.0f, 0.0f, {
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3800, 1, 0.8, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7200, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3.5, 1, 1 },
            { FilterType::HighShelf, 13000, 1, 0, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Drum Kit", "Pop", 1, 68.0f, 30.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1.1, 1.5, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 330, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 2, false, -24, 2.5, 2.5, 1, 1 },
            { FilterType::Bell, 3600, 0.9, 1.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.4, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Bass", "Pop", 3, 66.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 62, 1, 0, 1.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1.2, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 7000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Synth & Keys", "Pop", 9, 64.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 130, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 330, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Acoustic Guitar", "Pop", 4, 58.0f, 52.0f, 0.0f, {
            { FilterType::LowCut, 95, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 110, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 1.5, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Pop - Piano", "Pop", 5, 54.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 80, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 0.8, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Dembow Drums", "Reggaeton & Latin", 1, 78.0f, 24.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1.1, 1.8, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 2, false, -24, 2.5, 2.5, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Kick", "Reggaeton & Latin", 1, 78.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 1.2, 0.5, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 310, 1.4, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 2.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Snare & Rim", "Reggaeton & Latin", 1, 80.0f, 22.0f, 0.0f, {
            { FilterType::LowCut, 170, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 210, 1.2, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 720, 2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Latin Percussion", "Reggaeton & Latin", 6, 78.0f, 20.0f, 0.0f, {
            { FilterType::LowCut, 260, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 850, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4800, 1, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Vocal", "Reggaeton & Latin", 2, 62.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 95, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 1.2, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6800, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4.5, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Spanish Guitar", "Reggaeton & Latin", 4, 56.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 120, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3400, 1, 1.2, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Reggaeton & Latin - Synth & Pluck", "Reggaeton & Latin", 9, 66.0f, 38.0f, 0.0f, {
            { FilterType::LowCut, 160, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 380, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1.5, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Kick", "Rock & Metal", 1, 76.0f, 26.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1.4, 0.5, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 380, 1.4, 0, -3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 1, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Snare", "Rock & Metal", 1, 76.0f, 26.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 190, 1.2, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 850, 2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3600, 0.9, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Toms & Overheads", "Rock & Metal", 1, 66.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 70, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 120, 1.1, 0.5, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 0.9, 1.5, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1.5, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Bass Guitar", "Rock & Metal", 3, 66.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.4, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1100, 1.2, 1.2, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 5000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Rhythm Guitar - Crunch", "Rock & Metal", 7, 68.0f, 34.0f, 0.0f, {
            { FilterType::LowCut, 85, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 1.5, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6200, 1.6, 0, -2, StereoMode::Stereo, 100, 1, 2, false, -26, 3, 3, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Rhythm Guitar - High Gain", "Rock & Metal", 7, 72.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 95, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1, 0, -2.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 700, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1, 1.2, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5800, 1.6, 0, -3, StereoMode::Stereo, 100, 1, 2, false, -26, 3, 3, 1, 1 },
            { FilterType::HighCut, 8000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Lead Guitar", "Rock & Metal", 7, 62.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 1.5, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 1.6, 0, -2, StereoMode::Stereo, 100, 1, 2, false, -26, 3, 3, 1, 1 },
            { FilterType::HighCut, 9500, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Rock & Metal - Vocal", "Rock & Metal", 2, 62.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 1.2, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4.5, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Acoustic Guitar - Strummed", "Acoustic & Jazz", 4, 52.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 110, 1, 0, -1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1.5, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Acoustic Guitar - Fingerstyle", "Acoustic & Jazz", 4, 46.0f, 62.0f, 0.0f, {
            { FilterType::LowCut, 80, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 100, 1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 1.2, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 1.2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Upright Bass", "Acoustic & Jazz", 3, 48.0f, 62.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1.2, 0.8, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 5000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Piano", "Acoustic & Jazz", 5, 46.0f, 68.0f, 0.0f, {
            { FilterType::LowCut, 70, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 1, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.6, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Vocal - Natural", "Acoustic & Jazz", 2, 50.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 80, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 240, 1.2, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.6, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Drum Kit - Brushes & Room", "Acoustic & Jazz", 1, 52.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 40, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 90, 1.1, 0.8, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1.2, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Acoustic & Jazz - Horns & Sax", "Acoustic & Jazz", 11, 56.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 0.9, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1100, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 0.6, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Dusty Drums", "Lo-fi & Chill", 1, 58.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 45, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 7000, 1, -1.5, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 11000, 1, 0, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Rhodes & Keys", "Lo-fi & Chill", 5, 50.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 900, 0.9, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 6000, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 12000, 1, 0, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Warm Bass", "Lo-fi & Chill", 3, 56.0f, 62.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 210, 1.4, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 700, 1.2, 0.5, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 4500, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Vocal Sample", "Lo-fi & Chill", 2, 54.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1600, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Jazz Guitar", "Lo-fi & Chill", 4, 50.0f, 62.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 120, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2400, 1, 0.6, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 8000, 1, 0.6, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Lo-fi & Chill - Vinyl Texture Tame", "Lo-fi & Chill", 0, 40.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 0.9, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Gated Snare", "Synthwave", 1, 80.0f, 24.0f, 0.0f, {
            { FilterType::LowCut, 150, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.2, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 2, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Drums", "Synthwave", 1, 72.0f, 28.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1.1, 1.5, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 2, false, -24, 2.5, 2.5, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 1.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Arp Bass", "Synthwave", 3, 66.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1, 0, 1.4, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1000, 1.2, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 7000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Lead Synth", "Synthwave", 9, 70.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 170, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 380, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1.2, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 1, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Pad", "Synthwave", 10, 50.0f, 100.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1400, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 0.9, 0, 1.5, StereoMode::Side, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Synthwave - Retro Vocal", "Synthwave", 2, 56.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.8, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3.5, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Strings Section", "Cinematic", 8, 40.0f, 85.0f, 0.0f, {
            { FilterType::LowCut, 80, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 0.9, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1000, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Brass Section", "Cinematic", 12, 48.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 320, 0.9, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1200, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 0.8, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Woodwinds", "Cinematic", 13, 42.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 0.9, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1300, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 0.9, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Piano - Intimate", "Cinematic", 5, 40.0f, 75.0f, 0.0f, {
            { FilterType::LowCut, 70, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.1, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.4, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Epic Percussion", "Cinematic", 6, 62.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 35, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 1, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1.2, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Choir", "Cinematic", 2, 36.0f, 90.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 2.5, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Cinematic - Sub Boom & Braam", "Cinematic", 3, 52.0f, 90.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 4, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 42, 0.9, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 180, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1500, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 6000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Voce Pop", "Romanian Music", 2, 60.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 260, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 1, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6800, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Voce Populară", "Romanian Music", 2, 54.0f, 56.0f, 0.0f, {
            { FilterType::LowCut, 95, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 0.8, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3.5, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Acordeon", "Romanian Music", 5, 52.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 110, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1200, 0.9, 0.5, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1.2, 0.5, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 11000, 1, 0, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Vioară & Țambal", "Romanian Music", 8, 48.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 160, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 0.9, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 1, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Clarinet & Saxofon", "Romanian Music", 11, 54.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 330, 0.9, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1100, 0.8, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.9, 0.6, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Bas", "Romanian Music", 3, 64.0f, 46.0f, 0.0f, {
            { FilterType::LowCut, 32, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 80, 1, 0, 1.3, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 220, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 850, 1.2, 0.8, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 6000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Tobe & Percuție", "Romanian Music", 1, 68.0f, 30.0f, 0.0f, {
            { FilterType::LowCut, 34, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 75, 1.1, 1.4, -0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 330, 1.2, 0, -1.5, StereoMode::Stereo, 100, 1, 2, false, -24, 2.5, 2.5, 1, 1 },
            { FilterType::Bell, 3200, 0.9, 1.6, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Romanian Music - Sintetizator (Keyboard)", "Romanian Music", 9, 62.0f, 46.0f, 0.0f, {
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 0.8, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 1, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Sub Clean", "808", 3, 70.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 58, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 210, 1.5, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1, 1.2, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Trap Hard", "808", 3, 78.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 25, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 50, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 180, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2800, 1, 2.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4500, 1.5, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Translation (Small Speakers)", "808", 3, 66.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 28, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 60, 1, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 140, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.2, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Mono Sub", "808", 3, 68.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1, 0, 1, StereoMode::Mid, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 10000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Kick Pocket (external sidechain)", "808", 3, 70.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 55, 1.1, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -30, 4, 5, 2, 1 },
            { FilterType::Bell, 220, 1.4, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Tight Tail", "808", 3, 72.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 52, 0.9, 0, 0, StereoMode::Stereo, 100, 1, 2, true, -28, 3, 6, 1, 1 },
            { FilterType::Bell, 220, 1.4, 0, -1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Long Glide", "808", 3, 62.0f, 90.0f, 0.0f, {
            { FilterType::LowCut, 22, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 38, 0.9, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 56, 1.2, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 230, 1.3, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 1, 0, 0.6, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Distorted & Saturated", "808", 3, 70.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 70, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 350, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1200, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6000, 1.5, 0, -2.5, StereoMode::Stereo, 100, 1, 2, false, -26, 3, 3, 1, 1 },
            { FilterType::HighCut, 14000, 1, 0, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Reggaeton Boom", "808", 3, 72.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 24, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 48, 1, 0, 1.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 160, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 1, 1.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "808 - Lo-fi Warm", "808", 3, 60.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 65, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 6000, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Too Bright", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 3500, 0.8, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 9000, 1, -1, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 1.4, 0, 0, StereoMode::Stereo, 100, 1, 2, false, -28, 2.5, 3, 1, 1 } } },
        { "Fix - Muddy", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 250, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 2, false, -26, 2.5, 2.5, 1, 1 } } },
        { "Fix - Thin & Weak Low-Mids", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::LowShelf, 150, 1, 0, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Harsh Upper Mids", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 2800, 1.2, 0, -2, StereoMode::Stereo, 100, 1, 2, false, -28, 3, 3, 1, 1 },
            { FilterType::Bell, 4000, 1.4, -0.8, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Boxy", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 450, 1.5, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 650, 1.5, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Honky Mids", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 1000, 1.5, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 700, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Sub Cleanup", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 30, 1, 0, 0, StereoMode::Stereo, 100, 4, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 100, 1, 0, -0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Mono Bass (Side Low Cut)", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 3, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - De-Ess (Broad)", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 7000, 1.4, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -30, 4, 4, 1, 1 },
            { FilterType::HighShelf, 11000, 1, -0.5, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Dull - Add Air", "Fix", 0, 50.0f, 45.0f, 0.0f, {
            { FilterType::HighShelf, 10000, 1, 1.5, 2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Harsh Cymbals & Hats", "Fix", 6, 70.0f, 25.0f, 0.0f, {
            { FilterType::Bell, 6000, 1.5, 0, -2, StereoMode::Stereo, 100, 1, 2, false, -28, 3, 3, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Fix - Proximity & Plosives", "Fix", 2, 60.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 80, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1.1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Spoken Voice - Podcast - Male Voice", "Spoken Voice", 2, 55.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 80, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 180, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3200, 1, 0.8, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Spoken Voice - Podcast - Female Voice", "Spoken Voice", 2, 55.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3500, 1, 0.8, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 12000, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Spoken Voice - Broadcast Polish", "Spoken Voice", 2, 58.0f, 50.0f, 0.0f, {
            { FilterType::LowCut, 90, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 200, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 1, 1, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 1, 0.8, 0.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 4, 1, 1 },
            { FilterType::HighShelf, 11000, 1, 0, 1.2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Spoken Voice - Interview & Phone Clean-up", "Spoken Voice", 2, 52.0f, 55.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 300, 1, 0, -2, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1800, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 4000, 1.2, 0, -1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighCut, 9000, 1, 0, 0, StereoMode::Stereo, 100, 2, 0, false, 0, 0, 0, 1, 1 } } },
        { "Spoken Voice - Voice-over - Warm Documentary", "Spoken Voice", 2, 50.0f, 65.0f, 0.0f, {
            { FilterType::LowCut, 75, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 120, 1, 0, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 280, 1.1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 0.4, 1, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 2.5, 0, 0, StereoMode::Stereo, 100, 1, 3, false, -28, 4, 3.5, 1, 1 } } },
        { "Spoken Voice - Dialogue & Video Clarity", "Spoken Voice", 2, 60.0f, 48.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Stereo, 100, 3, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 1, 0, -1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 1, 1.2, 1.5, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5500, 1.2, 0.8, 0, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::HighShelf, 10000, 1, 0, 0.8, StereoMode::Stereo, 100, 1, 0, false, 0, 0, 0, 1, 1 } } },
        };
        auto addRow = [&list](const PRow& r) {
            FactoryPresetEntry e;
            e.name = r.name; e.category = r.cat; e.sourceType = static_cast<SourceType>(r.src);
            e.separation = r.sep; e.decayMs = r.dec; e.sensitivity = r.sens;
            e.globalPost = true; e.globalTransOn = false; e.globalTonalOn = false;
            e.bands = list.front().bands;                                  // the Default preset's disabled bands 1..24 are the starting point
            for (size_t i = 0; i < r.bands.size() && i < (size_t) kLegacyBands; ++i) {
                const auto& br = r.bands[i];
                const bool cut = br.type == FilterType::LowCut || br.type == FilterType::HighCut;
                BandSpec bs = e.bands[i];
                bs.enabled = true; bs.type = br.type; bs.freqHz = br.f; bs.q = cut ? 1.0 : br.q / 1.41421356237;
                bs.transientGainDb = br.tg; bs.tonalGainDb = br.ng; bs.stereoMode = br.st; bs.pan = br.pan; bs.width = br.w;
                bs.separateTonalStereo = br.sepTonal; bs.tonalStereoMode = br.tonalSt; bs.tonalPan = br.tonalPan; bs.tonalWidth = br.tonalW; bs.slopeIndex = br.slope;
                bs.dynEnabled = br.dynStreams != 0; bs.dynStreams = br.dynStreams != 0 ? br.dynStreams : 3; bs.dynExpand = br.expand;
                bs.thresholdDb = br.dynStreams != 0 ? br.thr : -18.0; bs.ratio = br.dynStreams != 0 ? br.ratio : 3.0; bs.rangeDb = br.dynStreams != 0 ? br.rng : 6.0;
                bs.scSource = br.scSource; bs.scScope = br.scScope;
                e.bands[i] = bs;
            }
            list.push_back(std::move(e));
        };
        for (const auto& r : rows) addRow(r);
        // Templates (appended after the 300 sound presets, so existing preset indices never move): Flat 5 / 6 / 7 = that many bands already on the graph at 0 dB
        // (Low Shelf first, High Shelf last, Bells between), Q 1.00 as displayed (true Q 0.7071), nothing changes in the sound until a node is moved.
        {
            struct Flat { const char* name; int n; std::array<double, 7> f; };
            static constexpr std::array<Flat, 3> flats = {{
                { "Templates - Flat 5", 5, {   80.0,  300.0, 1000.0,  3500.0, 10000.0,     0.0,     0.0 } },
                { "Templates - Flat 6", 6, {   60.0,  200.0,  600.0,  1800.0,  5000.0, 12000.0,     0.0 } },
                { "Templates - Flat 7", 7, {   50.0,  150.0,  400.0,  1000.0,  2500.0,  6000.0, 13000.0 } },
            }};
            for (const auto& fl : flats) {
                FactoryPresetEntry e;
                e.name = fl.name; e.category = "Templates"; e.sourceType = SourceType::Master;
                e.separation = 50.0f; e.decayMs = 45.0f; e.sensitivity = 0.0f; e.globalPost = true; e.globalTransOn = false; e.globalTonalOn = false;
                for (size_t i = 0; i < 8; ++i) {
                    const bool used = (int) i < fl.n;
                    const FilterType ty = !used ? FilterType::Bell : (i == 0 ? FilterType::LowShelf : ((int) i == fl.n - 1 ? FilterType::HighShelf : FilterType::Bell));
                    e.bands[i] = { (int) i + 1, used, ty, used ? fl.f[i] : 4600.0, 0.70710678, 0.0, 0.0, StereoMode::Stereo, 0.0, 100.0, false, -18.0, 3.0, 6.0 };
                }
                fillExtraBands(e.bands);
                list.push_back(std::move(e));
            }
        }
        // ---- V2.2.1: Widening (42 presets), appended AFTER the Templates so no earlier preset index moves. Authored in tools/gen_presets.py (mono sources: spectral panning, stereo sources: width on regions).
        {
            static const std::vector<PRow> widenRows = {
        { "Widening - Mono - Rhythm Guitar - Subtle", "Widening", 7, 45.0f, 40.0f, 0.0f, {
            { FilterType::Bell, 180, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -15, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 720, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 5000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 12000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 20, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Rhythm Guitar - Medium", "Widening", 7, 45.0f, 40.0f, 0.0f, {
            { FilterType::Bell, 180, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -27, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 360, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 36, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 8000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -40.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 12000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 36, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Rhythm Guitar - Wide", "Widening", 7, 45.0f, 40.0f, 0.0f, {
            { FilterType::Bell, 180, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -42, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 360, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 56, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 720, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 5000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 8000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -63, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 12000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 56, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Acoustic Guitar - Subtle", "Widening", 4, 40.0f, 55.0f, 0.0f, {
            { FilterType::Bell, 200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -12.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 5600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 13000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 20, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Acoustic Guitar - Medium", "Widening", 4, 40.0f, 55.0f, 0.0f, {
            { FilterType::Bell, 200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 31.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 3200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -40.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 13000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 36, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Acoustic Guitar - Wide", "Widening", 4, 40.0f, 55.0f, 0.0f, {
            { FilterType::Bell, 200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -35, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 49, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -63, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 3200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 5600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -63, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 13000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 56, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Synth Lead & Pluck - Subtle", "Widening", 9, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 250, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -12.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 20, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 7000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 15000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Synth Lead & Pluck - Medium", "Widening", 9, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 250, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 27, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 11000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 15000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 40.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Synth Lead & Pluck - Wide", "Widening", 9, 50.0f, 45.0f, 0.0f, {
            { FilterType::Bell, 250, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -35, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 42, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -56, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 7000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 11000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 15000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 63, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Pad - Subtle", "Widening", 10, 35.0f, 80.0f, 0.0f, {
            { FilterType::Bell, 150, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -20, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 14000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Pad - Medium", "Widening", 10, 35.0f, 80.0f, 0.0f, {
            { FilterType::Bell, 150, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -36, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 300, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 14000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 40.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Pad - Wide", "Widening", 10, 35.0f, 80.0f, 0.0f, {
            { FilterType::Bell, 150, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -56, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 300, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 14000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 63, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Keys & Piano - Subtle", "Widening", 5, 40.0f, 60.0f, 0.0f, {
            { FilterType::Bell, 220, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -20, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 880, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -8.3, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1760, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 8.3, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 7000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Keys & Piano - Medium", "Widening", 5, 40.0f, 60.0f, 0.0f, {
            { FilterType::Bell, 220, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -36, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 440, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -24.3, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 880, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -9, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1760, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 9, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 3500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 27, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 7000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 40.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Keys & Piano - Wide", "Widening", 5, 40.0f, 60.0f, 0.0f, {
            { FilterType::Bell, 220, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -56, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 440, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -37.8, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 880, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -14, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1760, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 14, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 3500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 42, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 7000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 63, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Strings & Brass - Subtle", "Widening", 8, 35.0f, 70.0f, 0.0f, {
            { FilterType::Bell, 250, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -15, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 8000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 20, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Strings & Brass - Medium", "Widening", 8, 35.0f, 70.0f, 0.0f, {
            { FilterType::Bell, 250, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -27, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 36, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -40.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 8000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 36, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Strings & Brass - Wide", "Widening", 8, 35.0f, 70.0f, 0.0f, {
            { FilterType::Bell, 250, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -42, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 56, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -63, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 8000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 56, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Hi-Hats & Percussion - Subtle", "Widening", 6, 60.0f, 25.0f, 0.0f, {
            { FilterType::Bell, 2500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -17.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 10000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 14000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Hi-Hats & Percussion - Medium", "Widening", 6, 60.0f, 25.0f, 0.0f, {
            { FilterType::Bell, 2500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -31.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 40.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 6500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 10000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 14000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -40.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Hi-Hats & Percussion - Wide", "Widening", 6, 60.0f, 25.0f, 0.0f, {
            { FilterType::Bell, 2500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -49, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 63, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 6500, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 10000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 14000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -63, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Backing Vocals - Subtle", "Widening", 2, 55.0f, 50.0f, 0.0f, {
            { FilterType::Bell, 300, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -12.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Backing Vocals - Medium", "Widening", 2, 55.0f, 50.0f, 0.0f, {
            { FilterType::Bell, 300, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 31.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -40.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 40.5, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Backing Vocals - Wide", "Widening", 2, 55.0f, 50.0f, 0.0f, {
            { FilterType::Bell, 300, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -35, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 600, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 49, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 1200, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -63, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 2400, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 4800, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -70, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 63, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Lead Vocal Air - Subtle", "Widening", 2, 55.0f, 50.0f, 0.0f, {
            { FilterType::Bell, 6000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -15, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 22.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 13000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -25, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Mono - Lead Vocal Air - Medium", "Widening", 2, 55.0f, 50.0f, 0.0f, {
            { FilterType::Bell, 6000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -27, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 9000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 40.5, false, StereoMode::Stereo, 0, 100 },
            { FilterType::Bell, 13000, 1.6, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, -45, false, StereoMode::Stereo, 0, 100 } } },
        { "Widening - Stereo - Pad & Synth - Subtle", "Widening", 10, 35.0f, 80.0f, 0.0f, {
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 450, 0.8, 0, 0, StereoMode::PanWidth, 105, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 },
            { FilterType::Bell, 1800, 0.8, 0, 0, StereoMode::PanWidth, 105, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 },
            { FilterType::Bell, 6000, 0.8, 0, 0, StereoMode::PanWidth, 105, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 },
            { FilterType::Bell, 12000, 0.8, 0, 0, StereoMode::PanWidth, 105, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 } } },
        { "Widening - Stereo - Pad & Synth - Wide", "Widening", 10, 35.0f, 80.0f, 0.0f, {
            { FilterType::LowCut, 140, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 450, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 },
            { FilterType::Bell, 1800, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 },
            { FilterType::Bell, 6000, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 },
            { FilterType::Bell, 12000, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 } } },
        { "Widening - Stereo - Drum Bus - Subtle", "Widening", 1, 55.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 },
            { FilterType::Bell, 1200, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 },
            { FilterType::Bell, 5000, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 },
            { FilterType::Bell, 11000, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 135 } } },
        { "Widening - Stereo - Drum Bus - Wide", "Widening", 1, 55.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 250, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 },
            { FilterType::Bell, 1200, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 },
            { FilterType::Bell, 5000, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 },
            { FilterType::Bell, 11000, 0.8, 0, 0, StereoMode::PanWidth, 100, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 170 } } },
        { "Widening - Stereo - Guitars - Subtle", "Widening", 7, 45.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 0.8, 0, 0, StereoMode::PanWidth, 110, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 130 },
            { FilterType::Bell, 1500, 0.8, 0, 0, StereoMode::PanWidth, 110, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 130 },
            { FilterType::Bell, 5000, 0.8, 0, 0, StereoMode::PanWidth, 110, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 130 },
            { FilterType::Bell, 10000, 0.8, 0, 0, StereoMode::PanWidth, 110, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 130 } } },
        { "Widening - Stereo - Guitars - Wide", "Widening", 7, 45.0f, 40.0f, 0.0f, {
            { FilterType::LowCut, 100, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 0.8, 0, 0, StereoMode::PanWidth, 120, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 165 },
            { FilterType::Bell, 1500, 0.8, 0, 0, StereoMode::PanWidth, 120, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 165 },
            { FilterType::Bell, 5000, 0.8, 0, 0, StereoMode::PanWidth, 120, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 165 },
            { FilterType::Bell, 10000, 0.8, 0, 0, StereoMode::PanWidth, 120, 1, 0, false, 0, 0, 0, 1, 1, 0, true, StereoMode::PanWidth, 0, 165 } } },
        { "Widening - Stereo - Keys - Subtle", "Widening", 5, 40.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 500, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Keys - Wide", "Widening", 5, 40.0f, 60.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 500, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2000, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Strings & Brass - Subtle", "Widening", 8, 35.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1500, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 10000, 0.8, 0, 0, StereoMode::PanWidth, 115, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Strings & Brass - Wide", "Widening", 8, 35.0f, 70.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 400, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1500, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 10000, 0.8, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Percussion Bus - Subtle", "Widening", 6, 60.0f, 25.0f, 0.0f, {
            { FilterType::LowCut, 200, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.8, 0, 0, StereoMode::PanWidth, 125, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 0.8, 0, 0, StereoMode::PanWidth, 125, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 12000, 0.8, 0, 0, StereoMode::PanWidth, 125, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Percussion Bus - Wide", "Widening", 6, 60.0f, 25.0f, 0.0f, {
            { FilterType::LowCut, 200, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.8, 0, 0, StereoMode::PanWidth, 160, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 7000, 0.8, 0, 0, StereoMode::PanWidth, 160, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 12000, 0.8, 0, 0, StereoMode::PanWidth, 160, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Mix Bus - Subtle", "Widening", 0, 50.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 1500, 0.7, 0, 0, StereoMode::PanWidth, 104, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6000, 0.6, 0, 0, StereoMode::PanWidth, 112, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 12000, 0.6, 0, 0, StereoMode::PanWidth, 116, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Mix Bus - Wide", "Widening", 0, 50.0f, 42.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 800, 0.7, 0, 0, StereoMode::PanWidth, 106, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 3000, 0.6, 0, 0, StereoMode::PanWidth, 122, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 8000, 0.6, 0, 0, StereoMode::PanWidth, 135, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 14000, 0.6, 0, 0, StereoMode::PanWidth, 140, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Master - Subtle", "Widening", 0, 45.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 5000, 0.6, 0, 0, StereoMode::PanWidth, 108, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 12000, 0.6, 0, 0, StereoMode::PanWidth, 112, 1, 0, false, 0, 0, 0, 1, 1 } } },
        { "Widening - Stereo - Master - Wide", "Widening", 0, 45.0f, 45.0f, 0.0f, {
            { FilterType::LowCut, 120, 1, 0, 0, StereoMode::Side, 100, 2, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 2500, 0.6, 0, 0, StereoMode::PanWidth, 108, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 6500, 0.6, 0, 0, StereoMode::PanWidth, 120, 1, 0, false, 0, 0, 0, 1, 1 },
            { FilterType::Bell, 13000, 0.6, 0, 0, StereoMode::PanWidth, 125, 1, 0, false, 0, 0, 0, 1, 1 } } },
            };
            for (const auto& r : widenRows) addRow(r);
        }
        return list;
    }();
    return presets;
}

} // namespace fidiu
