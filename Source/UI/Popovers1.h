#pragma once
// Bottom-bar popovers: Stereo & sidechain (band), Source tuning + Smart Analyze, Analyzer, Global Dynamics, Output.
#include "Widgets.h"
#include "../PluginProcessor.h"

namespace fidiu::ui {

struct Ctx {
    FidiuSplitEQAudioProcessor& proc; ParamSet& ps;
    std::function<void()> commit;
    std::function<int()> sel;               // currently selected band
    std::function<void(const juce::String&)> toast;
};

// Small helper: a label drawn left of a control
inline void drawLabel(juce::Graphics& g, const juce::String& t, juce::Rectangle<int> r) { g.setColour(pal().text3); g.setFont(uiSemi(11.0f)); g.drawText(t, r, juce::Justification::centredLeft); }
inline void drawSection(juce::Graphics& g, const juce::String& t, juce::Rectangle<int> r) { g.setColour(pal().text3); g.setFont(uiBold(10.0f)); g.drawText(t.toUpperCase(), r, juce::Justification::centredLeft); }

// ------------------------------------------------------------------------------------------------
class StereoPop : public PopCard {
public:
    StereoPop(Ctx c, int& stereoChRef) : cx(c), stereoCh(stereoChRef) {
        link.accent(pal().amber); link.setButtonText(tr("Link", "Leag\304\203")); addAndMakeVisible(link);
        link.onClick = [this] { auto& h = band(); const bool v = !h.link.getBool(); h.link.commitBool(v); if (v) copyTtoN(); cx.commit(); };
        seg.setItems({ juce::String::fromUTF8(FIDIU_GLYPH_T " Transient"), juce::String::fromUTF8(FIDIU_GLYPH_N " Tonal") }); seg.setSmall(true); seg.setAccents({ transColour(pal()), tonalColour(pal()) }); addAndMakeVisible(seg);
        seg.onChange = [this](int i) { stereoCh = i; };
        static const char* en[6] = { "Stereo", "Left", "Right", "Mid", "Side", "Pan / Width" };
        for (int i = 0; i < 6; ++i) { modes[(size_t) i].setButtonText(en[i]); modes[(size_t) i].accent(pal().sky); addAndMakeVisible(modes[(size_t) i]); modes[(size_t) i].onClick = [this, i] { writeStereo(i); }; }
        for (auto* s : { &pan, &width }) { addChildComponent(*s); s->onBegin = [this] {}; }
        pan.setRange(-100, 100, 0, 1); width.setRange(0, 200, 100, 1);
        pan.onInput = [this](double v) { writePan((float) v); }; width.onInput = [this](double v) { writeWidth((float) v); };
    }
    static constexpr int kW = 276;
    int wantedHeight() const { return 12 + 22 + 8 + 24 + 8 + 3 * 30 + (panWidthShown() ? 56 : 0) + 12; }   // stereo placement only: the detector scope / source (Dynamic sidechain) live in the inspector
    void refresh() {
        auto& h = band(); const bool lk = h.link.getBool(); link.setOn(lk); if (lk) stereoCh = 0; seg.setSelected(stereoCh); seg.setAlpha(lk ? 0.4f : 1.0f);
        const int m = curMode(); for (int i = 0; i < 6; ++i) modes[(size_t) i].setOn(i == m);
        const bool pw = m == 5; if (pan.isVisible() != pw) { pan.setVisible(pw); width.setVisible(pw); resized(); if (onSizeChange) onSizeChange(); }
        pan.setValue(curPan()); width.setValue(curWidth());
        repaint();
    }
    std::function<void()> onSizeChange;
    void paint(juce::Graphics& g) override {
        PopCard::paint(g); drawSection(g, tr("Stereo placement", "Plasare stereo"), { 14, 14, 150, 18 });
        int y = 12 + 22 + 8 + 24 + 8 + 3 * 30; if (panWidthShown()) { drawLabel(g, tr("Pan", "Pan"), { 14, y + 2, 44, 22 }); drawLabel(g, tr("Width", "L\304\203time"), { 14, y + 30, 44, 22 });
            g.setColour(pal().text); g.setFont(mono(10.5f)); g.drawText(juce::String((int) curPan()), juce::Rectangle<int>(getWidth() - 56, y + 2, 44, 22), juce::Justification::centredRight); g.drawText(juce::String((int) curWidth()) + "%", juce::Rectangle<int>(getWidth() - 56, y + 30, 44, 22), juce::Justification::centredRight); y += 56; }
    }
    void resized() override {
        link.setBounds(getWidth() - 14 - 56, 12, 56, 22);
        seg.setBounds(14, 12 + 22 + 8, getWidth() - 28, 24);
        const int y0 = 12 + 22 + 8 + 24 + 8, w = (getWidth() - 28 - 6) / 2;
        for (int i = 0; i < 6; ++i) modes[(size_t) i].setBounds(14 + (i % 2) * (w + 6), y0 + (i / 2) * 30, w, 26);
        int y = y0 + 90; if (panWidthShown()) { pan.setBounds(60, y, getWidth() - 60 - 62, 24); width.setBounds(60, y + 28, getWidth() - 60 - 62, 24); y += 56; }
    }
private:
    Ctx cx; int& stereoCh; FButton link{ "", FButton::Mini }; FSeg seg; std::array<FButton, 6> modes; FSlider pan, width;
    BandHandles& band() { return cx.ps.b[(size_t) cx.sel()]; }
    bool panWidthShown() const { return curMode() == 5; }
    int curMode() const { auto& h = const_cast<StereoPop*>(this)->band(); return (h.link.getBool() || stereoCh == 0) ? h.stereo.getInt() : h.nStereo.getInt(); }
    float curPan() const { auto& h = const_cast<StereoPop*>(this)->band(); return (h.link.getBool() || stereoCh == 0) ? h.pan.get() : h.nPan.get(); }
    float curWidth() const { auto& h = const_cast<StereoPop*>(this)->band(); return (h.link.getBool() || stereoCh == 0) ? h.width.get() : h.nWidth.get(); }
    void copyTtoN() { auto& h = band(); h.nStereo.commit((float) h.stereo.getInt()); h.nPan.commit(h.pan.get()); h.nWidth.commit(h.width.get()); }
    void writeStereo(int m) { auto& h = band(); const bool lk = h.link.getBool(); if (lk || stereoCh == 0) h.stereo.commit((float) m); if (lk || stereoCh == 1) h.nStereo.commit((float) m); cx.commit(); }
    void writePan(float v) { auto& h = band(); const bool lk = h.link.getBool(); if (lk || stereoCh == 0) h.pan.commit(v); if (lk || stereoCh == 1) h.nPan.commit(v); }
    void writeWidth(float v) { auto& h = band(); const bool lk = h.link.getBool(); if (lk || stereoCh == 0) h.width.commit(v); if (lk || stereoCh == 1) h.nWidth.commit(v); }
};

// ------------------------------------------------------------------------------------------------
class SourcePop : public PopCard {
public:
    explicit SourcePop(Ctx c) : cx(c) {
        srcBtn.chevron(); srcBtn.alignLeft(); srcBtn.textFn([this] { return sourceName(); }); addAndMakeVisible(srcBtn);
        srcBtn.onClick = [this] { juce::PopupMenu m; const int cur = cx.ps.g.sourceType.getInt(); auto names = sourceNames();
            for (int i = 0; i < names.size(); ++i) m.addItem(names[i], true, i == cur, [this, i] { cx.ps.g.sourceType.commit((float) i); cx.commit(); });
            fidiu::ui::showMenuIn(m, juce::PopupMenu::Options().withTargetComponent(&srcBtn).withMinimumWidth(srcBtn.getWidth())); };
        srcBtn.setTooltip(tr("Separator profile: how the detector splits Transient from Tonal (attack and release times matched to the source). General is the neutral profile. It does not change what Analyze does.",
            "Profil separator: cum desparte detectorul Transient de Tonal (timpi de atac \310\231i revenire potrivi\310\233i sursei). General este profilul neutru. Nu schimb\304\203 ce face Analyze."));
        auto mk = [&](const char* l, PH p, juce::Colour c, std::function<juce::String(float)> f) { FKnob::Cfg k; k.label = l; k.param = p; k.colour = c; k.fmt = std::move(f); k.onCommit = cx.commit; auto kn = std::make_unique<FKnob>(k); addAndMakeVisible(*kn); return kn; };
        kSep = mk("SEPARATION", cx.ps.g.separation, pal().amber, [](float v) { return juce::String((int) std::round(v)) + " %"; });
        kDec = mk("DECAY", cx.ps.g.decay, pal().silver, [](float v) { return juce::String((int) std::round(v)) + " ms"; });
        kSens = mk("SENSITIVITY", cx.ps.g.sensitivity, pal().sky, [](float v) { return fmtDb(v); });
        analyze.accent(pal().amber); addAndMakeVisible(analyze); analyze.onClick = [this] { onAnalyze(); };
        profile.chevron(); profile.alignLeft(); profile.textFn([this] { return juce::String::fromUTF8(fidiu::getAnalyzeProfileName((fidiu::AnalyzeProfile) profIdx, prefs().ro)); }); addAndMakeVisible(profile);
        profile.onClick = [this] { juce::PopupMenu m; for (int i = 0; i < fidiu::kNumAnalyzeProfiles; ++i) m.addItem(juce::String::fromUTF8(fidiu::getAnalyzeProfileName((fidiu::AnalyzeProfile) i, prefs().ro)), true, i == profIdx, [this, i] { profIdx = i; if (i == (int) fidiu::AnalyzeProfile::FullMixMaster && !touchedAll && !fidiu::InstanceRegistry::getInstance().getPeerInstances(cx.proc.getInstanceId()).empty()) allTracks = true; repaint(); });
            fidiu::ui::showMenuIn(m, juce::PopupMenu::Options().withTargetComponent(&profile).withMinimumWidth(profile.getWidth())); };
        profile.setTooltip(tr("Tells Analyze what kind of sound it is listening to, so it proposes matching bands. Auto Detect lets it decide. After applying, the separator profile follows the result.",
            "Spune lui Analyze ce fel de sunet ascult\304\203, ca s\304\203 propun\304\203 benzile potrivite. Detectare automat\304\203 \303\256l las\304\203 s\304\203 decid\304\203. Dup\304\203 aplicare, profilul separator se potrive\310\231te singur cu rezultatul."));
        allBtn.setButtonText(tr("All tracks", "Toate pistele")); allBtn.accent(pal().amber); addAndMakeVisible(allBtn); allBtn.onClick = [this] { allTracks = !allTracks; touchedAll = true; };
        learnBtn.setButtonText(juce::String::fromUTF8("\342\210\236 ") + tr("Learn", "\303\216nva\310\233\304\203")); learnBtn.accent(pal().green); addAndMakeVisible(learnBtn); learnBtn.setTooltip(tr("Keeps listening past the automatic stop until you press Apply now. It never re-applies by itself.",
            "Continu\304\203 s\304\203 asculte \310\231i dup\304\203 oprirea automat\304\203, p\303\242n\304\203 ape\310\231i Aplic\304\203 acum. Nu reaplic\304\203 niciodat\304\203 singur\304\203.")); learnBtn.onClick = [this] { learn = !learn; };
        strength.setRange(0, 150, 100, 1); strength.accent = pal().amber; addAndMakeVisible(strength);
        strength.onInput = [this](double v) { cx.proc.setSmartAnalyzeStrength((float) v); };
        undoBtn.setButtonText(tr("Undo", "Anuleaz\304\203")); addAndMakeVisible(undoBtn); undoBtn.onClick = [this] { cx.proc.undoSmartAnalyze(); if (cx.commit) cx.commit(); };
        modeSeg.setItems({ tr("Rapid", "Rapid"), tr("Normal", "Normal"), tr("Deep", "Profund") }); modeSeg.setSmall(true); addAndMakeVisible(modeSeg);
        modeSeg.setSelected(cx.proc.analyzeMode.load()); modeSeg.onChange = [this](int i) { cx.proc.setSmartAnalyzeMode(i); };
        modeSeg.setTooltip(tr("How long Analyze listens. Rapid: a fixed 3 s window (6 s for Full mix). Normal: stops by itself when the result stops changing (about 6 to 30 s of audio). Deep: the same, but waits longer (15 to 60 s) and is the most reliable on a whole song.",
            "C\303\242t timp ascult\304\203 Analyze. Rapid: fereastr\304\203 fix\304\203 de 3 s (6 s la Full mix). Normal: se opre\310\231te singur c\303\242nd rezultatul nu se mai schimb\304\203 (circa 6 p\303\242n\304\203 la 30 s de audio). Profund: la fel, dar a\310\231teapt\304\203 mai mult (15 p\303\242n\304\203 la 60 s) \310\231i e cel mai sigur pe o pies\304\203 \303\256ntreag\304\203."));
        styleSeg.setItems({ tr("Neutral", "Neutru"), tr("Bright", "Luminos"), tr("Warm", "Cald") }); styleSeg.setSmall(true); addAndMakeVisible(styleSeg);
        styleSeg.setSelected(cx.proc.analyzeStyle.load()); styleSeg.onChange = [this](int i) { cx.proc.setSmartAnalyzeStyle(i); if (cx.commit) cx.commit(); repaint(); };
        styleSeg.setTooltip(tr("Moves the target the analysis aims for: Neutral = balanced, Bright = more air and presence, Warm = softer highs and a little more body. Changing it re-plans from the same measurement.",
            "Mut\304\203 inta pe care o urm\304\203re\310\231te analiza: Neutru = echilibrat, Luminos = mai mult aer \310\231i prezen\310\233\304\203, Cald = \303\256nalte mai bl\303\242nde \310\231i pu\310\233in mai mult corp. Dac\304\203 \303\256l schimbi, planul se recalculeaz\304\203 din aceea\310\231i m\304\203sur\304\203toare."));
        saveBtn.accent(pal().amber); addAndMakeVisible(saveBtn); saveBtn.onClick = [this] {
            const auto& sol = cx.proc.getLastAnalyzeSolution(); if (!sol.valid) return;
            auto pn = juce::String::fromUTF8(fidiu::getAnalyzeProfileName(sol.appliedProfile, prefs().ro)); const int par = pn.indexOfChar('('); if (par > 0) pn = pn.substring(0, par).trim();
            const auto name = juce::String("Smart - ") + pn;
            if (cx.proc.saveAnalyzeAsPreset(name) && cx.toast) cx.toast(tr("Saved as preset: ", "Salvat ca preset: ") + name); };
        saveBtn.setTooltip(tr("Saves the current state as your own preset (\"Smart - <source>\"), a starting point you can come back to.",
            "Salveaz\304\203 starea curent\304\203 ca preset propriu (\"Smart - <surs\304\203>\"), un punct de plecare la care po\310\233i reveni."));
    }
    static constexpr int kW = 410, kH = 800;
    juce::StringArray sourceNames() const {
        juce::StringArray n; if (auto* c = dynamic_cast<juce::AudioParameterChoice*>(cx.ps.g.sourceType.p)) n = c->choices; return n;
    }
    juce::String sourceName() const { auto n = sourceNames(); const int i = cx.ps.g.sourceType.getInt(); return i >= 0 && i < n.size() ? n[i] : juce::String(); }
    void refresh() {
        for (auto* k : { kSep.get(), kDec.get(), kSens.get() }) k->refresh();
        const bool cap = cx.proc.smartAnalyze.isCapturing();
        analyze.setButtonText(cap ? tr("Apply now", "Aplic\304\203 acum") : tr("Analyze", "Analizeaz\304\203"));
        allBtn.setOn(allTracks); learnBtn.setOn(learn); undoBtn.setEnabled(cx.proc.canUndoSmartAnalyze());
        saveBtn.setEnabled(!cap && cx.proc.getLastAnalyzeSolution().valid);
        { auto pn = juce::String::fromUTF8(fidiu::getAnalyzeProfileName(cx.proc.getLastAnalyzeSolution().appliedProfile, prefs().ro)); const int par = pn.indexOfChar('('); if (par > 0) pn = pn.substring(0, par).trim();
          const auto t = cx.proc.getLastAnalyzeSolution().valid ? tr("Save as preset \"Smart - ", "Salveaz\304\203 ca preset \"Smart - ") + pn + "\"" : tr("Save as preset", "Salveaz\304\203 ca preset");
          if (t != saveText) { saveText = t; saveBtn.setButtonText(t); } }
        const int pct = (int) std::round(cx.proc.analyzeStrengthPct.load()); if ((int) strength.getValue() != pct) strength.setValue(pct);
        repaint();
    }
    void paint(juce::Graphics& g) override {
        PopCard::paint(g); const auto& p = pal();
        auto Y = [](int n) { return kY0 + n; };
        drawSection(g, tr("Source Tuning", "Reglare surs\304\203"), { 14, 12, 200, 16 });
        drawSection(g, tr("Smart Analyze", "Smart Analyze"), { 14, Y(0), 200, 16 });
        g.setColour(p.text3); g.setFont(uiBold(9.0f));
        g.drawText(tr("SEPARATOR PROFILE", "PROFIL SEPARATOR"), juce::Rectangle<int>(14, 28, getWidth() - 28, 12), juce::Justification::centredLeft);
        g.drawText(tr("ANALYZE AS", "ANALIZEAZ\304\202 CA"), juce::Rectangle<int>(128, Y(16), getWidth() - 142, 12), juce::Justification::centredLeft);

        const auto& sm = cx.proc.smartAnalyze; const auto& sol = cx.proc.getLastAnalyzeSolution();
        const bool cap = sm.isCapturing(); const bool have = !cap && sol.valid; const int mode = sm.getListenMode();

        // listening status + stability bar
        {
            juce::String l, r; const double sec = sm.getActiveSeconds(); const juce::String dot = juce::String::fromUTF8(" \302\267 ");
            if (cap) {
                if (sm.isWaitingForAudio()) l = tr("Waiting for audio...", "A\310\231tept semnal...");
                else l = tr("Listening... ", "Ascult... ") + juce::String((int) std::round(sec)) + " s " + tr("of audio", "audio");
                if (sm.isContinuousLearn()) r = tr("Learning: press Apply now", "\303\216nv\304\203\310\233are: apas\304\203 Aplic\304\203 acum");
                else if (mode == 0) r = juce::String(sec, 1) + " / " + juce::String(sm.getTargetWindowSeconds(), 0) + " s";
                else r = tr("Stability ", "Stabilitate ") + juce::String((int) std::round(sm.getStability01() * 100.0f)) + " %";
            } else if (have) l = tr("Analysis done", "Analiz\304\203 gata") + dot + juce::String((int) std::round(sm.getActiveSeconds())) + " s " + tr("of audio", "audio");
            else l = tr("Press Analyze to start listening.", "Apas\304\203 Analizeaz\304\203 ca s\304\203 \303\256nceap\304\203 s\304\203 asculte.");
            g.setFont(uiSemi(11.0f)); g.setColour(p.text2); g.drawText(l, juce::Rectangle<int>(14, Y(100), getWidth() - 140, 16), juce::Justification::centredLeft);
            g.setColour(p.amber); g.drawText(r, juce::Rectangle<int>(getWidth() - 200, Y(100), 186, 16), juce::Justification::centredRight);
            const float prog = cap ? sm.getStability01() : (have ? 1.0f : 0.0f);
            auto bar = juce::Rectangle<float>(14, (float) Y(120), (float) getWidth() - 28, 6);
            g.setColour(juce::Colours::black.withAlpha(0.3f)); g.fillRoundedRectangle(bar, 3.0f); g.setColour(p.amber); g.fillRoundedRectangle(bar.withWidth(bar.getWidth() * juce::jlimit(0.0f, 1.0f, prog)), 3.0f);
            if (cap && mode != 0 && !sm.isContinuousLearn()) { const float tx = bar.getX() + bar.getWidth() * 0.9f; g.setColour(p.text); g.drawLine(tx, bar.getY() - 3.0f, tx, bar.getBottom() + 3.0f, 1.2f); }
        }
        // detected source
        {
            drawSection(g, tr("Detected source", "Surs\304\203 detectat\304\203"), { 14, Y(134), 200, 14 });
            std::array<fidiu::SourceCandidate, 3> cands{}; int n = 0;
            if (profIdx != 0) { cands[0] = { (fidiu::AnalyzeProfile) profIdx, 100 }; n = 1; }
            else { const auto& src = cap ? sm.getLiveCandidates() : sol.candidates; if (cap || sol.valid) for (const auto& c : src) if (c.pct > 0) cands[(size_t) n++] = c; }
            for (int i = 0; i < n; ++i) {
                const int yy = Y(150) + i * 17; auto nm = juce::String::fromUTF8(fidiu::getAnalyzeProfileName(cands[(size_t) i].profile, prefs().ro)); const int par = nm.indexOfChar('('); if (par > 0) nm = nm.substring(0, par).trim();
                g.setFont(i == 0 ? uiBold(11.0f) : ui(11.0f)); g.setColour(i == 0 ? p.text : p.text2); g.drawText(nm, juce::Rectangle<int>(14, yy, 150, 15), juce::Justification::centredLeft);
                auto b = juce::Rectangle<float>(170, (float) yy + 4.0f, (float) getWidth() - 170 - 62, 7.0f);
                g.setColour(juce::Colours::black.withAlpha(0.3f)); g.fillRoundedRectangle(b, 3.5f); g.setColour(i == 0 ? p.green : p.sky); g.fillRoundedRectangle(b.withWidth(b.getWidth() * (float) cands[(size_t) i].pct * 0.01f), 3.5f);
                g.setColour(p.text2); g.setFont(mono(10.5f)); g.drawText(profIdx != 0 ? tr("selected", "ales") : juce::String(cands[(size_t) i].pct) + " %", juce::Rectangle<int>(getWidth() - 14 - 56, yy, 56, 15), juce::Justification::centredRight);
            }
            if (have && sol.unclearSource) { g.setColour(p.amber); g.setFont(ui(10.5f)); g.drawText(tr("Unclear source: neutral target, only safe corrections", "Surs\304\203 neclar\304\203: int\304\203 neutr\304\203, doar corec\310\233ii sigure"), juce::Rectangle<int>(14, Y(204), getWidth() - 28, 16), juce::Justification::centredLeft); }
            else if (have && sol.mastered) { g.setColour(p.text3); g.setFont(ui(10.5f)); g.drawText(tr("Looks like a limited master: gentle corrections only", "Arat\304\203 ca un master limitat: doar corec\310\233ii u\310\231oare"), juce::Rectangle<int>(14, Y(204), getWidth() - 28, 16), juce::Justification::centredLeft); }
            else if (have && sol.monoSource) { g.setColour(p.violet); g.setFont(ui(10.5f)); g.drawText(tr("Mono source: see the Widening presets (Presets > Widening)", "Surs\304\203 mono: vezi preseturile Widening (Presets > Widening)"), juce::Rectangle<int>(14, Y(204), getWidth() - 28, 16), juce::Justification::centredLeft); }
        }
        // graph
        if (have) paintGraph(g, juce::Rectangle<int>(14, Y(226), getWidth() - 28, 88), sol);
        else { auto gr = juce::Rectangle<float>(14.0f, (float) Y(226), (float) getWidth() - 28.0f, 88.0f); g.setColour(juce::Colours::black.withAlpha(0.2f)); g.fillRoundedRectangle(gr, 6.0f); }
        // problems list
        drawSection(g, tr("Problems found", "Probleme g\304\203site"), { 14, Y(320), 200, 14 });
        if (have) {
            if (sol.correctionCount == 0) { g.setColour(p.text2); g.setFont(ui(11.0f)); g.drawText(tr("No major problems found. Nothing needs correcting.", "Nu am g\304\203sit probleme majore. Nu e nimic de corectat."), juce::Rectangle<int>(14, Y(338), getWidth() - 28, 20), juce::Justification::centredLeft); }
            for (int i = 0; i < sol.correctionCount; ++i) paintRow(g, i, sol);
            int on = 0; for (int i = 0; i < sol.correctionCount; ++i) if (sol.corrections[(size_t) i].enabled) ++on;
            juce::String sum;
            if (sol.correctionCount > 0) sum = juce::String(on) + " " + tr("of", "din") + " " + juce::String(sol.correctionCount) + " " + tr("corrections active", "corec\310\233ii active") + juce::String::fromUTF8(" \302\267 ") + tr("deviation from target ", "abatere fa\310\233\304\203 de int\304\203 ") + juce::String(sol.deviationBeforeDb, 1) + juce::String::fromUTF8(" \342\206\222 ") + juce::String(sol.deviationAfterDb, 1) + " dB";
            g.setColour(p.green); g.setFont(uiSemi(10.5f)); g.drawText(sum, juce::Rectangle<int>(14, Y(496), getWidth() - 28, 16), juce::Justification::centredLeft);
        }
        drawLabel(g, tr("Strength", "Intensitate"), { 194, Y(518), 60, 26 });
        g.setColour(p.text); g.setFont(mono(10.5f)); g.drawText(juce::String((int) strength.getValue()) + "%", juce::Rectangle<int>(getWidth() - 14 - 40, Y(518), 40, 26), juce::Justification::centredRight);
        // status
        juce::String s, s2;
        if (have) {
            s = tr("Applied: ", "Aplicat: ") + juce::String::fromUTF8(fidiu::getAnalyzeProfileName(sol.appliedProfile, prefs().ro)) + " (" + juce::String(sol.confidencePct) + "%)";
            s2 = juce::String::fromUTF8("\342\206\222 ") + tr("separator profile: ", "profil separator: ") + sourceName(); }
        g.setColour(p.text2); g.setFont(ui(11.0f)); g.drawText(s, juce::Rectangle<int>(14, Y(588), getWidth() - 28, 18), juce::Justification::centredLeft);
        if (s2.isNotEmpty()) { g.setColour(p.amber); g.drawText(s2, juce::Rectangle<int>(14, Y(606), getWidth() - 28, 18), juce::Justification::centredLeft); }
    }
    void resized() override {
        auto Y = [](int n) { return kY0 + n; };
        srcBtn.setBounds(14, 42, getWidth() - 28, 28);
        const int kw = (getWidth() - 28) / 3; kSep->setBounds(14, 80, kw, 74); kDec->setBounds(14 + kw, 80, kw, 74); kSens->setBounds(14 + 2 * kw, 80, kw, 74);
        analyze.setBounds(14, Y(28), 104, 28); profile.setBounds(128, Y(28), getWidth() - 142, 28);
        modeSeg.setBounds(14, Y(66), 170, 26); allBtn.setBounds(190, Y(66), 100, 26); learnBtn.setBounds(296, Y(66), getWidth() - 296 - 14, 26);
        styleSeg.setBounds(14, Y(518), 170, 26); strength.setBounds(252, Y(518), getWidth() - 252 - 58, 26);
        saveBtn.setBounds(14, Y(552), getWidth() - 28 - 80, 28); undoBtn.setBounds(getWidth() - 14 - 74, Y(552), 74, 28);
    }
    void mouseDown(const juce::MouseEvent& e) override {
        const auto& sol = cx.proc.getLastAnalyzeSolution();
        if (!cx.proc.smartAnalyze.isCapturing() && sol.valid)
            for (int i = 0; i < sol.correctionCount; ++i) if (toggleRect(i, sol.correctionCount).contains(e.getPosition())) {
                cx.proc.setAnalyzeCorrectionEnabled(i, !sol.corrections[(size_t) i].enabled); if (cx.commit) cx.commit(); repaint(); return; }
        PopCard::mouseDown(e);
    }
    int profIdx = 0; bool allTracks = false, learn = false, touchedAll = false;
private:
    static constexpr int kY0 = 172;
    juce::String saveText;
    Ctx cx; FButton srcBtn{ "", FButton::Flat }, analyze{ "Analyze", FButton::Flat }, profile{ "", FButton::Flat }, allBtn{ "", FButton::Flat }, learnBtn{ "", FButton::Flat }, undoBtn{ "", FButton::Mini }, saveBtn{ "", FButton::Flat };
    std::unique_ptr<FKnob> kSep, kDec, kSens; FSlider strength; FSeg modeSeg, styleSeg;
    juce::Rectangle<int> rowRect(int i, int count) const {
        const int cols = count > 7 ? 2 : 1, rows = (count + cols - 1) / cols, cw = (getWidth() - 28 - (cols - 1) * 6) / cols, c = i / rows, r = i % rows;
        return { 14 + c * (cw + 6), kY0 + 338 + r * 22, cw, 20 };
    }
    juce::Rectangle<int> toggleRect(int i, int count) const { const auto r = rowRect(i, count); return { r.getX() + 24, r.getY() + 3, 28, 14 }; }
    static juce::String hzText(double f) { return f >= 1000.0 ? juce::String(f / 1000.0, 1) + " kHz" : juce::String((int) std::round(f)) + " Hz"; }
    static juce::String corrTitle(const fidiu::AnalyzeCorrection& c) {
        using K = fidiu::CorrectionKind;
        switch (c.kind) {
            case K::Rumble: return tr("Rumble below ", "Zgomot grav sub ") + hzText(c.freqHz);
            case K::StereoBass: return tr("Wide bass below ", "Bas lat sub ") + hzText(c.freqHz);
            case K::Resonance: return tr("Resonance ", "Rezonan\310\233\304\203 ") + hzText(c.freqHz);
            case K::Tonal: {
                const double f = c.freqHz; const int z = f < 60 ? 0 : f < 150 ? 1 : f < 350 ? 2 : f < 700 ? 3 : f < 1500 ? 4 : f < 4000 ? 5 : f < 9000 ? 6 : 7;
                static const char* en1[8] = { "Sub excess", "Boomy low end", "Mud", "Boxy", "Nasal", "Harsh", "Sibilant / bright", "Too much air" };
                static const char* en2[8] = { "Weak sub", "Thin low end", "Lacks body", "Hollow", "Hollow mids", "Lacks presence", "Dull", "Lacks air" };
                static const char* ro1[8] = { "Sub \303\256n exces", "Grav \303\256n exces", "Noroi", "Cutie (boxy)", "Nazal", "Aspru", "Sibilant / str\304\203lucitor", "Prea mult aer" };
                static const char* ro2[8] = { "Sub slab", "Grav sub\310\233ire", "Lips\304\203 de corp", "Gol", "Medii goale", "Lips\304\203 de prezen\310\233\304\203", "Mat", "Lips\304\203 de aer" };
                const bool much = c.deviationDb > 0.0;
                return tr(much ? en1[z] : en2[z], much ? ro1[z] : ro2[z]) + " " + hzText(f);
            }
            case K::TransientBalance: {
                const int band = c.variant % 10; const bool up = c.variant >= 10;
                static const char* enB[3] = { "lows", "mids", "highs" }; static const char* roB[3] = { "joase", "medii", "\303\256nalte" };
                return up ? tr("Attack too soft in the ", "Atac prea moale \303\256n ") + tr(enB[band], roB[band]) : tr("Too punchy in the ", "Prea percutant \303\256n ") + tr(enB[band], roB[band]);
            }
            case K::Dynamics: return c.variant == 1 ? tr("Dynamics too flat", "Dinamic\304\203 prea turtit\304\203") : tr("Level swings too much", "Nivel prea fluctuant");
            case K::Dynamic: {
                const double f = c.freqHz; const int z = f < 150 ? 0 : f < 700 ? 1 : f < 3000 ? 2 : f < 6000 ? 3 : 4;
                static const char* en[5] = { "Boom", "Mud swells", "Harshness", "Harsh peaks", "Sibilance" };
                static const char* ro[5] = { "Boom", "Noroi pe v\303\242rfuri", "Asprime", "V\303\242rfuri aspre", "Sibilan\310\233\304\203" };
                return tr("Dynamic: ", "Dinamic: ") + tr(en[z], ro[z]) + " " + hzText(f);
            }
        }
        return {};
    }
    static juce::String corrDetail(const fidiu::AnalyzeCorrection& c) {
        using K = fidiu::CorrectionKind; static const int kSlope[6] = { 6, 12, 18, 24, 36, 48 };
        const juce::String arrow = juce::String::fromUTF8(" \342\206\222 "), dot = juce::String::fromUTF8(" \302\267 ");
        switch (c.kind) {
            case K::Rumble: return "Low Cut " + hzText(c.freqHz) + dot + juce::String(kSlope[juce::jlimit(0, 5, c.variant)]) + " dB/oct";
            case K::StereoBass: return tr("Side Low Cut ", "Low Cut pe Side ") + hzText(c.freqHz) + tr(" (mono bass)", " (bas mono)");
            case K::Resonance: return tr("Cut ", "Atenuare ") + fmtDb(c.gainDb) + dot + "Q " + juce::String(c.q, 1);
            case K::Tonal: return juce::String(std::abs(c.deviationDb), 1) + " dB " + (c.deviationDb > 0.0 ? tr("over target", "peste \310\233int\304\203") : tr("under target", "sub \310\233int\304\203")) + arrow + fmtDb(c.gainDb);
            case K::TransientBalance: return "Transient " + fmtDb(c.gainDb) + tr(" around ", " \303\256n jur de ") + hzText(c.freqHz);
            case K::Dynamic: return tr("only on peaks, up to ", "doar pe v\303\242rfuri, p\303\242n\304\203 la ") + juce::String(std::abs(c.gainDb), 1) + " dB" + dot + (c.variant == 1 ? "Transient" : "Tonal") + dot + juce::String(c.attackMs, 0) + " / " + juce::String(c.releaseMs, 0) + " ms";
            case K::Dynamics: return tr(c.variant == 1 ? "Transient expand " : "Transient compress ", c.variant == 1 ? "Transient expandare " : "Transient compresie ") + juce::String(c.gainDb, 1) + " dB" + tr(" around ", " \303\256n jur de ") + hzText(c.freqHz);
        }
        return {};
    }
    void paintRow(juce::Graphics& g, int i, const fidiu::AnalyzeSolution& sol) {
        const auto& p = pal(); const auto& c = sol.corrections[(size_t) i]; const auto r = rowRect(i, sol.correctionCount); const bool on = c.enabled;
        g.setColour(juce::Colours::white.withAlpha(0.05f)); g.fillRoundedRectangle(r.toFloat(), 5.0f);
        g.setColour((c.kind == fidiu::CorrectionKind::Dynamic ? p.violet : p.amber).withAlpha(on ? 1.0f : 0.35f)); g.fillEllipse((float) r.getX() + 3.0f, (float) r.getCentreY() - 8.0f, 16.0f, 16.0f);
        g.setColour(juce::Colours::black); g.setFont(uiBold(10.0f)); g.drawText(juce::String(i + 1), juce::Rectangle<int>(r.getX() + 3, r.getCentreY() - 8, 16, 16), juce::Justification::centred);
        const auto t = toggleRect(i, sol.correctionCount).toFloat();
        g.setColour(on ? p.green.withAlpha(0.35f) : juce::Colours::black.withAlpha(0.3f)); g.fillRoundedRectangle(t, 7.0f); g.setColour(on ? p.green : p.text3); g.drawRoundedRectangle(t.reduced(0.5f), 7.0f, 1.0f);
        g.fillEllipse(on ? t.getRight() - 12.0f : t.getX() + 2.0f, t.getY() + 2.0f, 10.0f, 10.0f);
        const int tx = r.getX() + 60; const int sevW = sol.correctionCount > 7 ? 0 : 44; const int tw = r.getRight() - tx - sevW - 4;
        const auto title = corrTitle(c); const auto detail = corrDetail(c);
        g.setFont(uiBold(10.5f)); const int w1 = juce::jmin(tw, (int) std::ceil(g.getCurrentFont().getStringWidthFloat(title)) + 6);
        g.setColour(on ? p.text : p.text3); g.drawText(title, juce::Rectangle<int>(tx, r.getY(), w1, r.getHeight()), juce::Justification::centredLeft, true);
        g.setFont(ui(10.0f)); g.setColour(on ? p.text2 : p.text3); if (tw - w1 > 20) g.drawText(detail, juce::Rectangle<int>(tx + w1, r.getY(), tw - w1, r.getHeight()), juce::Justification::centredLeft, true);
        if (sevW > 0) { auto b = juce::Rectangle<float>((float) r.getRight() - 46.0f, (float) r.getCentreY() - 3.0f, 40.0f, 6.0f); g.setColour(juce::Colours::black.withAlpha(0.3f)); g.fillRoundedRectangle(b, 3.0f);
            g.setColour((c.kind == fidiu::CorrectionKind::Dynamic ? p.violet : (c.severity > 0.5f ? p.amber : p.silver)).withAlpha(on ? 1.0f : 0.35f)); g.fillRoundedRectangle(b.withWidth(40.0f * c.severity), 3.0f); }
    }
    void paintGraph(juce::Graphics& g, juce::Rectangle<int> gr, const fidiu::AnalyzeSolution& sol) {
        const auto& p = pal();
        g.setColour(juce::Colours::black.withAlpha(0.28f)); g.fillRoundedRectangle(gr.toFloat(), 6.0f);
        auto fx = [&](double f) { return (float) gr.getX() + 6.0f + ((float) gr.getWidth() - 12.0f) * (float) ((std::log10(f) - std::log10(20.0)) / 3.0); };
        auto fy = [&](double db) { return (float) gr.getCentreY() - (float) db * ((float) gr.getHeight() * 0.5f - 6.0f) / 14.0f; };
        g.setFont(ui(8.5f));
        for (double f : { 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0 }) {
            g.setColour(juce::Colours::white.withAlpha(0.06f)); g.drawLine(fx(f), (float) gr.getY() + 3.0f, fx(f), (float) gr.getBottom() - 12.0f, 1.0f);
            g.setColour(p.text3); g.drawText(f >= 1000.0 ? juce::String((int) (f / 1000.0)) + "k" : juce::String((int) f), juce::Rectangle<int>((int) fx(f) - 14, gr.getBottom() - 12, 28, 11), juce::Justification::centred);
        }
        g.setColour(juce::Colours::white.withAlpha(0.10f)); g.drawLine((float) gr.getX() + 4.0f, fy(0.0), (float) gr.getRight() - 4.0f, fy(0.0), 1.0f);
        auto line = [&](const std::array<float, fidiu::kCurvePoints>& v, juce::Colour col, float w, bool dashed) {
            if (!dashed) { juce::Path path; for (int k = 0; k < fidiu::kCurvePoints; ++k) { const float x = fx(sol.curveFreq[k]), y = juce::jlimit((float) gr.getY() + 2.0f, (float) gr.getBottom() - 12.0f, fy(v[(size_t) k])); if (k == 0) path.startNewSubPath(x, y); else path.lineTo(x, y); }
                g.setColour(col); g.strokePath(path, juce::PathStrokeType(w)); return; }
            g.setColour(col);
            for (int k = 0; k + 1 < fidiu::kCurvePoints; k += 2) g.drawLine(fx(sol.curveFreq[k]), juce::jlimit((float) gr.getY() + 2.0f, (float) gr.getBottom() - 12.0f, fy(v[(size_t) k])), fx(sol.curveFreq[k + 1]), juce::jlimit((float) gr.getY() + 2.0f, (float) gr.getBottom() - 12.0f, fy(v[(size_t) k + 1])), w);
        };
        line(sol.curveMeasured, p.text3, 1.6f, false); line(sol.curveTarget, p.sky, 1.2f, true); line(sol.curveAfter, p.green, 2.0f, false);
        for (int i = 0; i < sol.correctionCount; ++i) {
            const auto& c = sol.corrections[(size_t) i]; using K = fidiu::CorrectionKind; if (c.kind != K::Rumble && c.kind != K::Resonance && c.kind != K::Tonal && c.kind != K::Dynamic) continue;
            const int k = juce::jlimit(0, fidiu::kCurvePoints - 1, (int) std::round((fidiu::kCurvePoints - 1) * std::log(c.freqHz / 20.0) / std::log(1000.0)));
            const float x = fx(c.freqHz), y = juce::jlimit((float) gr.getY() + 9.0f, (float) gr.getBottom() - 20.0f, fy(sol.curveMeasured[(size_t) k]) - 10.0f);
            g.setColour((c.kind == K::Dynamic ? p.violet : p.amber).withAlpha(c.enabled ? 1.0f : 0.35f)); g.fillEllipse(x - 6.5f, y - 6.5f, 13.0f, 13.0f);
            g.setColour(juce::Colours::black); g.setFont(uiBold(8.5f)); g.drawText(juce::String(i + 1), juce::Rectangle<int>((int) x - 7, (int) y - 7, 14, 14), juce::Justification::centred);
        }
        g.setFont(ui(8.5f)); int lx = gr.getX() + 8; const juce::String names[3] = { tr("measured", "m\304\203surat"), tr("target", "int\304\203"), tr("after corrections", "dup\304\203 corec\310\233ii") }; const juce::Colour cols[3] = { p.text3, p.sky, p.green };
        for (int k = 0; k < 3; ++k) { g.setColour(cols[k]); g.drawLine((float) lx, (float) gr.getY() + 8.0f, (float) lx + 14.0f, (float) gr.getY() + 8.0f, 2.0f); g.setColour(p.text3); const int w = (int) g.getCurrentFont().getStringWidthFloat(names[k]) + 4; g.drawText(names[k], juce::Rectangle<int>(lx + 18, gr.getY() + 2, w, 12), juce::Justification::centredLeft); lx += 18 + w + 10; }
    }
    void onAnalyze() {
        if (cx.proc.smartAnalyze.isCapturing()) { cx.proc.applySmartAnalyzeNow(true); if (cx.commit) cx.commit(); }
        else cx.proc.startSmartAnalyze((fidiu::AnalyzeProfile) juce::jlimit(0, fidiu::kNumAnalyzeProfiles - 1, profIdx), allTracks, learn);
    }
};

// ------------------------------------------------------------------------------------------------
class AnalyzerPop : public PopCard {
public:
    struct Hooks { std::function<void(bool)> setGpu; std::function<int()> renderState; std::function<void()> openInstances; };   // renderState: 0 CPU, 1 GPU, 2 CPU while the GPU is wanted but unavailable
    AnalyzerPop(Ctx c, std::function<void()> prefsChanged, std::function<void(bool)> freeze, Hooks h) : cx(c), changed(std::move(prefsChanged)), onFreeze(std::move(freeze)), hooks(std::move(h)) {
        render.setItems({ "CPU", "GPU" }); render.setSmall(true); addAndMakeVisible(render);
        render.setAccents({ pal().amber, pal().green });
        render.onChange = [this](int i) { if (hooks.setGpu) hooks.setGpu(i == 1); refresh(); };
        render.setTooltip(tr("GPU: the analyzer is drawn with OpenGL (lowest CPU load; it switches off by itself if the driver or another plug-in has problems). CPU: safest next to other plug-ins.", "GPU: analizorul se deseneaz\304\203 cu OpenGL (consum minim de CPU; se opre\310\231te singur dac\304\203 driverul sau alt plug-in are probleme). CPU: cea mai sigur\304\203 al\304\203turi de alte plug-in-uri."));
        pre.setButtonText("Pre"); post.setButtonText("Post"); sc.setButtonText("SC / Ext");
        for (auto* b : { &pre, &post, &sc, &freezeBtn, &peakBtn, &grabBtn }) { b->accent(pal().amber); addAndMakeVisible(*b); }
        auto dotOf = [](FButton& b) { b.dot([&b] { return b.isOn() ? pal().amber : pal().text3.withAlpha(0.7f); }); };
        dotOf(freezeBtn); dotOf(peakBtn); dotOf(grabBtn);
        pre.onClick = [this] { prefs().anPre = !prefs().anPre; prefs().save(); changed(); }; post.onClick = [this] { prefs().anPost = !prefs().anPost; prefs().save(); changed(); };
        sc.onClick = [this] { prefs().anSC = !prefs().anSC; prefs().save(); changed(); };
        freezeBtn.setButtonText(tr("Freeze", "\303\216nghea\310\233\304\203")); freezeBtn.onClick = [this] { prefs().freeze = !prefs().freeze; onFreeze(prefs().freeze); };
        peakBtn.setButtonText(tr("Peak hold", "Peak hold")); peakBtn.onClick = [this] { prefs().anPeak = !prefs().anPeak; prefs().save(); changed(); };
        grabBtn.setButtonText("Grab"); grabBtn.onClick = [this] { prefs().grabOn = !prefs().grabOn; prefs().save(); changed(); };
        grabBtn.setTooltip(tr("Spectrum Grab: hold the mouse still over the spectrum, or press and hold, to freeze it and pick a peak.", "Spectrum Grab: \310\233ine mouse-ul nemi\310\231cat peste spectru sau ap\304\203sa\310\233i lung, ca s\304\203-l \303\256nghe\310\233i \310\231i s\304\203 alegi un v\303\242rf."));
        freezeBtn.setTooltip(tr("Freezes the analyzer display.", "\303\216nghea\310\233\304\203 afi\310\231ajul analizorului."));
        peakBtn.setTooltip(tr("Keeps the highest level of every frequency on screen.", "P\304\203streaz\304\203 pe ecran nivelul maxim al fiec\304\203rei frecven\310\233e."));
        speed.setItems({ "Slow", "Medium", "Fast" }); speed.setSmall(true); addAndMakeVisible(speed); speed.onChange = [this](int i) { cx.ps.g.analyzerSpeed.commit((float) i); };
        tilt.setRange(0, 9, 4.5, 0.5); tilt.accent = pal().amber; addAndMakeVisible(tilt); tilt.onInput = [this](double v) { prefs().tilt = (float) v; prefs().save(); changed(); };
        peerBtn.alignLeft(); peerBtn.textFn([this] { return peerName(); }); addAndMakeVisible(peerBtn);
        changeBtn.setButtonText(tr("Change...", "Schimb\304\203...")); changeBtn.accent(pal().violet); addAndMakeVisible(changeBtn);
        peerBtn.onClick = changeBtn.onClick = [this] { if (hooks.openInstances) hooks.openInstances(); };
        peerBtn.onClick = [this] { if (hooks.openInstances) hooks.openInstances(); };
        openBtn.icon([](juce::Graphics& g, juce::Rectangle<float> r, juce::Colour col) {   // two overlapping windows = open that instance
            g.setColour(col); const auto a = juce::Rectangle<float>(r.getX() + 1, r.getY() + 4, 9, 9), b = juce::Rectangle<float>(r.getX() + 5, r.getY() + 1, 9, 9);
            g.drawRoundedRectangle(a, 1.5f, 1.4f); g.drawRoundedRectangle(b, 1.5f, 1.4f); });
        addAndMakeVisible(openBtn); openBtn.setTooltip(tr("Open the editor of the selected instance.", "Deschide editorul instan\310\233ei selectate."));
        openBtn.onClick = [this] { const auto id = cx.proc.getSelectedMaskingPeerId(); if (id) fidiu::InstanceRegistry::getInstance().openInstanceEditor(id); };
    }
    static constexpr int kW = 300, kArrowH = 8, kBodyH = 290, kH = kBodyH + kArrowH;   // the arrow points down to the Analyzer button of the bottom bar
    juce::String peerName() const { const auto id = cx.proc.getSelectedMaskingPeerId(); if (!id) return tr("Choose track...", "Alege pista..."); auto n = fidiu::InstanceRegistry::getInstance().getDisplayNameForId(id); return n.isEmpty() ? tr("Choose track...", "Alege pista...") : n; }
    void refresh() { pre.setOn(prefs().anPre); post.setOn(prefs().anPost); sc.setOn(prefs().anSC); freezeBtn.setOn(prefs().freeze); peakBtn.setOn(prefs().anPeak); grabBtn.setOn(prefs().grabOn); speed.setSelected(cx.ps.g.analyzerSpeed.getInt()); tilt.setValue(prefs().tilt); { const int rs = hooks.renderState ? hooks.renderState() : 0; render.setSelected(rs == 1 ? 1 : 0); renderWarn = rs == 2; } repaint(); }
    void paint(juce::Graphics& g) override {
        const auto& p = pal();
        auto r = getLocalBounds().toFloat().reduced(1.0f).withTrimmedBottom((float) kArrowH);
        const auto base = frostedBase(p.light, p.panel2).withAlpha((float) bgAlpha / 255.0f);
        const auto edge = p.light ? juce::Colours::black.withAlpha(0.12f) : juce::Colours::white.withAlpha(0.12f);
        g.setColour(base); g.fillRoundedRectangle(r, (float) radius); g.setColour(edge); g.drawRoundedRectangle(r, (float) radius, 1.0f);
        if (arrowX >= 0) {   // small arrow under the card, pointing at the Analyzer button
            const float ax = (float) juce::jlimit(radius + 8, getWidth() - radius - 8, arrowX), y0 = r.getBottom();
            juce::Path a; a.startNewSubPath(ax - 7.0f, y0 - 0.5f); a.lineTo(ax, y0 + (float) kArrowH - 1.0f); a.lineTo(ax + 7.0f, y0 - 0.5f); a.closeSubPath();
            g.setColour(base); g.fillPath(a); g.setColour(edge); g.strokePath(a, juce::PathStrokeType(1.0f));
            g.setColour(base); g.fillRect(ax - 6.0f, y0 - 1.5f, 12.0f, 2.5f);
        }
        const auto line = [&](int y) { g.setColour(p.line.withAlpha(0.8f)); g.fillRect(12.0f, (float) y, (float) getWidth() - 24.0f, 1.0f); };
        drawSection(g, tr("Source", "Surs\303\242"), { 14, 10, 200, 16 }); line(62);
        drawSection(g, tr("Reference", "Referin\310\233\304\203"), { 14, 68, 200, 16 }); drawLabel(g, "vs", { 14, 90, 40, 26 }); line(124);
        drawSection(g, tr("Response", "R\304\203spuns"), { 14, 130, 200, 16 });
        drawLabel(g, tr("Speed", "Vitez\304\203"), { 14, 150, 54, 24 }); drawLabel(g, "Tilt", { 14, 180, 54, 22 }); drawLabel(g, tr("Render", "Randare"), { 14, 210, 54, 24 });
        if (renderWarn) { g.setColour(p.coral); g.setFont(ui(10.5f)); g.drawText(tr("GPU unavailable, CPU in use", "GPU indisponibil, se folose\310\231te CPU"), juce::Rectangle<int>(14, 236, getWidth() - 28, 14), juce::Justification::centredLeft); }
        g.setColour(p.amber); g.setFont(mono(11.0f)); g.drawText(juce::String(tilt.getValue(), 1) + " dB/oct", juce::Rectangle<int>(getWidth() - 12 - 76, 180, 76, 22), juce::Justification::centredRight);
        line(254);
    }
    void resized() override {
        const int W = getWidth(), g = 4, w3 = (W - 24 - 2 * g) / 3;
        pre.setBounds(12, 28, w3, 26); post.setBounds(12 + w3 + g, 28, w3, 26); sc.setBounds(12 + 2 * (w3 + g), 28, W - 24 - 2 * (w3 + g), 26);
        openBtn.setBounds(W - 12 - 30, 90, 30, 26); changeBtn.setBounds(W - 12 - 30 - 6 - 74, 90, 74, 26); peerBtn.setBounds(56, 90, W - 56 - 12 - 30 - 6 - 74 - 6, 26);
        speed.setBounds(68, 150, W - 68 - 12, 24); tilt.setBounds(62, 180, W - 62 - 12 - 76 - 4, 22); render.setBounds(68, 210, W - 68 - 12, 24);
        freezeBtn.setBounds(12, 262, w3, 26); peakBtn.setBounds(12 + w3 + g, 262, w3, 26); grabBtn.setBounds(12 + 2 * (w3 + g), 262, W - 24 - 2 * (w3 + g), 26);
    }
private:
    Ctx cx; std::function<void()> changed; std::function<void(bool)> onFreeze; Hooks hooks; bool renderWarn = false;
    FSeg render; FButton changeBtn{ "", FButton::Flat };
    FButton pre{ "", FButton::Flat }, post{ "", FButton::Flat }, sc{ "", FButton::Flat }, freezeBtn{ "", FButton::Flat }, peakBtn{ "", FButton::Flat }, grabBtn{ "", FButton::Flat }, peerBtn{ "", FButton::Flat }, openBtn{ "", FButton::Icon };
    FSeg speed; FSlider tilt;
};

// ------------------------------------------------------------------------------------------------
class GlobalDynPop : public PopCard {
public:
    explicit GlobalDynPop(Ctx c) : cx(c) {
        route.setItems({ "Pre EQ", "Post EQ" }); addAndMakeVisible(route); route.onChange = [this](int i) { cx.ps.g.gdPost.commitBool(i == 1); cx.commit(); };
        auto& g = cx.ps.g;
        auto mkK = [&](const char* l, PH p, juce::Colour col, std::function<juce::String(float)> f) { FKnob::Cfg k; k.label = l; k.param = p; k.colour = col; k.fmt = std::move(f); k.onCommit = cx.commit; auto kn = std::make_unique<FKnob>(k); addAndMakeVisible(*kn); return kn; };
        auto db = [](float v) { return juce::String(v, 1) + " dB"; }; auto rt = [](float v) { return juce::String(v, 1) + ":1"; };
        kT[0] = mkK("THRESH", g.gTransThresh, transColour(pal()), db); kT[1] = mkK("RATIO", g.gTransRatio, transColour(pal()), rt); kT[2] = mkK("RANGE", g.gTransRange, compColour(pal()), db);
        kN[0] = mkK("THRESH", g.gTonalThresh, tonalColour(pal()), db); kN[1] = mkK("RATIO", g.gTonalRatio, tonalColour(pal()), rt); kN[2] = mkK("RANGE", g.gTonalRange, compColour(pal()), db);
        onT.accent(transColour(pal())); onN.accent(tonalColour(pal()));
        onT.setButtonText("On"); onN.setButtonText("On");
        for (auto* b : { &onT, &onN }) addAndMakeVisible(*b);
        // Compress | Expand: two clearly different colours (lime / ultramarine) instead of one On-Off "Expand" button
        for (auto* sg : { &modeT, &modeN }) { sg->setItems({ tr("Compress", "Compress"), tr("Expand", "Expand") }); sg->setAccents({ compColour(pal()), expTextColour(pal()) }); sg->setSmall(true); addAndMakeVisible(*sg); }
        modeT.onChange = [this](int i) { cx.ps.g.gTransExp.commitBool(i == 1); cx.commit(); }; modeN.onChange = [this](int i) { cx.ps.g.gTonalExp.commitBool(i == 1); cx.commit(); };
        onT.onClick = [this] { cx.ps.g.gTransOn.toggle(); cx.commit(); }; onN.onClick = [this] { cx.ps.g.gTonalOn.toggle(); cx.commit(); };
    }
    static constexpr int kW = 372, kH = 290;
    void refresh() { auto& g = cx.ps.g; route.setSelected(g.gdPost.getBool() ? 1 : 0); onT.setOn(g.gTransOn.getBool()); onN.setOn(g.gTonalOn.getBool()); { const bool eT = g.gTransExp.getBool(), eN = g.gTonalExp.getBool(); modeT.setSelected(eT ? 1 : 0); modeN.setSelected(eN ? 1 : 0); kT[2]->cfg.colour = eT ? expTextColour(pal()) : compColour(pal()); kN[2]->cfg.colour = eN ? expTextColour(pal()) : compColour(pal()); }
        for (auto& k : kT) k->refresh(); for (auto& k : kN) k->refresh(); repaint(); }
    void paint(juce::Graphics& g) override {
        PopCard::paint(g); drawSection(g, tr("Global Dynamics", "Dinamic\304\203 global\304\203"), { 14, 12, 200, 16 });
        g.setColour(transColour(pal())); g.setFont(uiBold(11.0f)); g.drawText(juce::String::fromUTF8(FIDIU_GLYPH_T " TRANSIENT"), juce::Rectangle<int>(14, 74, 110, 20), juce::Justification::centredLeft);
        g.setColour(tonalColour(pal())); g.drawText(juce::String::fromUTF8(FIDIU_GLYPH_N " TONAL"), juce::Rectangle<int>(14, 182, 110, 20), juce::Justification::centredLeft);
        auto gr = [&](float v, int y) { const float a = std::abs(v); g.setColour(juce::Colours::black.withAlpha(0.3f)); g.fillRoundedRectangle(14, (float) y, (float) getWidth() - 28, 4, 2.0f); g.setColour(pal().coral); g.fillRoundedRectangle(14, (float) y, ((float) getWidth() - 28) * std::clamp(a / 18.0f, 0.0f, 1.0f), 4, 2.0f); };
        gr(cx.proc.globalTransGrDb.load(), 98); gr(cx.proc.globalTonalGrDb.load(), 206);
    }
    void resized() override {
        route.setBounds(14, 36, 160, 26);
        onT.setBounds(getWidth() - 14 - 156 - 4 - 50, 72, 50, 24); modeT.setBounds(getWidth() - 14 - 156, 72, 156, 24); onN.setBounds(getWidth() - 14 - 156 - 4 - 50, 180, 50, 24); modeN.setBounds(getWidth() - 14 - 156, 180, 156, 24);
        const int kw = (getWidth() - 28) / 3; for (int i = 0; i < 3; ++i) { kT[(size_t) i]->setBounds(14 + i * kw, 106, kw, 74); kN[(size_t) i]->setBounds(14 + i * kw, 212, kw, 74); }
    }
private:
    Ctx cx; FSeg route, modeT, modeN; std::array<std::unique_ptr<FKnob>, 3> kT, kN; FButton onT{ "", FButton::Mini }, onN{ "", FButton::Mini };
};

// ------------------------------------------------------------------------------------------------
class OutputPop : public PopCard {
public:
    explicit OutputPop(Ctx c) : cx(c) {
        // order = the order of the knobs below (Transient, Tonal, Output): display index 0 / 1 / 2 = audition 1 (Transient) / 2 (Tonal) / 0 (Split Mix)
        aud.setItems({ juce::String::fromUTF8(FIDIU_GLYPH_T " Transient"), juce::String::fromUTF8(FIDIU_GLYPH_N " Tonal"), "Split Mix" }); aud.setAccents({ transColour(pal()), tonalColour(pal()), pal().silver }); addAndMakeVisible(aud);
        aud.onChange = [this](int i) { cx.ps.g.audition.commit((float) (i == 2 ? 0 : i + 1)); };
        delta.icon([](juce::Graphics& g, juce::Rectangle<float> r, juce::Colour c) { icons::delta(g, r, c); }); delta.accent(deltaColour()); addAndMakeVisible(delta);
        delta.onClick = [this] { cx.ps.g.delta.toggle(); };
        delta.setTooltip(tr("Delta: plays only the difference between the processed and the input signal, so you hear exactly what the plug-in changes.", "Delta: red\304\203 doar diferen\310\233a dintre semnalul procesat \310\231i cel de intrare, ca s\304\203 auzi exact ce schimb\304\203 plug-in-ul."));
        auto mkK = [&](const juce::String& l, PH p, juce::Colour col) { FKnob::Cfg k; k.label = l; k.param = p; k.colour = col; k.bipolar = true; k.fmt = [](float v) { return fmtDb(v); }; k.onCommit = cx.commit; k.ringSize = l == "OUTPUT" ? 100.0f : 46.0f; auto kn = std::make_unique<FKnob>(k); addAndMakeVisible(*kn); return kn; };
        kT = mkK(juce::String::fromUTF8(FIDIU_GLYPH_T " TRANSIENT"), cx.ps.g.transOut, transColour(pal())); kN = mkK(juce::String::fromUTF8(FIDIU_GLYPH_N " TONAL"), cx.ps.g.tonalOut, pal().sky); kO = mkK("OUTPUT", cx.ps.g.outGain, pal().silver);
        lm.accent(pal().green); lm.setButtonText(tr("1:1  Level Match", "1:1  Egalizare volum")); addAndMakeVisible(lm); lm.onClick = [this] { cx.ps.g.levelMatch.toggle(); };
        lm.trailing([this] { return fmtDb(cx.proc.levelMatchDb.load()); });
    }
    static constexpr int kW = 330, kH = 346;
    void refresh() { { const int a = cx.ps.g.audition.getInt(); aud.setSelected(a == 0 ? 2 : a - 1); } delta.setOn(cx.ps.g.delta.getBool()); lm.setOn(cx.ps.g.levelMatch.getBool()); kT->refresh(); kN->refresh(); kO->refresh(); repaint(); }
    void paint(juce::Graphics& g) override {
        PopCard::paint(g); drawSection(g, tr("Listen", "Ascultare"), { 14, 12, 200, 16 }); drawSection(g, tr("Output", "Ie\310\231ire"), { 14, 74, 200, 16 }); drawSection(g, tr("Bypass level match", "Egalizare volum la bypass"), { 14, 252, 280, 16 });
        auto pill = [&](const juce::String& t, int x) { const float w = mono(10.0f).getStringWidthFloat(t) + 14; g.setColour(juce::Colours::black.withAlpha(0.28f)); g.fillRoundedRectangle((float) x, 316.0f, w, 20, 10.0f); g.setColour(pal().text2); g.setFont(mono(10.0f)); g.drawText(t, juce::Rectangle<float>((float) x, 316.0f, w, 20), juce::Justification::centred); return x + (int) w + 6; };
        int x = 14; x = pill("64-bit", x); x = pill("0.0 ms", x); pill(juce::String(cx.proc.getSampleRateSafe() / 1000.0, 1) + " kHz", x);
    }
    void resized() override {
        delta.setBounds(getWidth() - 14 - 30, 8, 30, 24); aud.setBounds(14, 34, getWidth() - 28, 28); const int bw = 176, sx = 14 + bw + 8, sw = getWidth() - 14 - sx; kO->setBounds(14, 92, bw, 150); kT->setBounds(sx, 92, sw, 74); kN->setBounds(sx, 168, sw, 74);   // big Output ring on the left, Transient / Tonal stacked on the right
        lm.setBounds(14, 272, getWidth() - 28, 34);
    }
private:
    Ctx cx; FSeg aud; std::unique_ptr<FKnob> kT, kN, kO; FButton lm{ "", FButton::Flat }, delta{ "", FButton::Icon };
};

} // namespace fidiu::ui
