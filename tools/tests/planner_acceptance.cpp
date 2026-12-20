#include "DSP/SmartPlanner.h"
#include <cstdio>
#include <functional>
using namespace fidiu;
static double gauss(double f,double f0,double oct,double amp){double x=std::log2(f/f0)/oct;return amp*std::exp(-0.5*x*x);}
static int fails=0;
#define CHECK(c,msg) do{ if(!(c)){ printf("  FAIL: %s\n",msg); fails++; } else printf("  ok:   %s\n",msg);}while(0)
static PlannerStats make(AnalyzeProfile p,std::function<double(double)> extra){ PlannerStats st; const auto& fam=SmartPlanner::familyFor(p);
  for(size_t i=0;i<256;i++){ double f=SmartPlanner::binFreq(i); double v=SmartPlanner::targetDb(fam,f,0)-30.0+extra(f); st.p50[i]=v; st.p25[i]=v-1.0; st.p90[i]=v+4; st.trans[i]=v-9; st.tonal[i]=v-1; st.tP50[i]=v-9; st.tP90[i]=v-5; st.nP50[i]=v-1; st.nP90[i]=v+3; } st.valid=true; st.streamValid=true; return st; }
static const AnalyzeCorrection* find(const AnalyzeSolution& s, CorrectionKind k, double f0, double tol){ for(int i=0;i<s.correctionCount;i++){ auto& c=s.corrections[i]; if(c.kind==k && std::abs(std::log2(c.freqHz/f0))<tol) return &c; } return nullptr; }
int main(){
  AnalyzeFeatures ft; ft.activeSeconds=20; ft.erbShare={0.2,0.2,0.2,0.2,0.1,0.1}; ft.subSideToMidDb=-6; ft.crestFactorDb=10; ft.ttRatioOverallDb=-2.5; ft.peakDb=-3;
  { printf("A) mix with mud 240, resonance 310, rumble 22, harsh 3.2k, wide bass\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::FullMixMaster;
    auto st=make(pr.profile,[](double f){return gauss(f,240,0.5,5)+gauss(f,310,0.07,8)+gauss(f,22,0.35,12)+gauss(f,3200,0.45,4.5);});
    SmartPlanner::plan(st,ft,pr,s); printf("  corrections=%d dev %.2f -> %.2f\n",s.correctionCount,s.deviationBeforeDb,s.deviationAfterDb);
    CHECK(find(s,CorrectionKind::Rumble,27,0.3)!=nullptr,"rumble Low Cut near 27 Hz");
    CHECK(find(s,CorrectionKind::StereoBass,120,0.1)!=nullptr,"mono bass on Side");
    CHECK(find(s,CorrectionKind::Resonance,310,0.06)!=nullptr,"resonance at 310 Hz");
    CHECK(find(s,CorrectionKind::Tonal,250,0.4)!=nullptr,"mud cut around 240-300 Hz");
    CHECK(find(s,CorrectionKind::Tonal,3200,0.3)!=nullptr,"harsh cut around 3.2 kHz");
    CHECK(s.deviationAfterDb < 0.6*s.deviationBeforeDb,"deviation drops by more than 40 %");
    CHECK(s.correctionCount<=kPlanBands,"band budget respected"); }
  { printf("B) vocals with sibilance 7k and mud 280\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::Vocals; ft.subSideToMidDb=-30;
    auto st=make(pr.profile,[](double f){return gauss(f,7000,0.2,8)+gauss(f,280,0.45,4.5);});
    SmartPlanner::plan(st,ft,pr,s); printf("  corrections=%d dev %.2f -> %.2f\n",s.correctionCount,s.deviationBeforeDb,s.deviationAfterDb);
    CHECK(find(s,CorrectionKind::Resonance,7000,0.25)!=nullptr || find(s,CorrectionKind::Tonal,7000,0.3)!=nullptr,"sibilance cut around 7 kHz");
    CHECK(find(s,CorrectionKind::Tonal,280,0.4)!=nullptr,"mud cut around 280 Hz");
    CHECK(s.deviationAfterDb < s.deviationBeforeDb,"deviation drops"); }
  { printf("C) clean mix: nothing to do\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::FullMixMaster; ft.subSideToMidDb=-30;
    auto st=make(pr.profile,[](double){return 0.0;}); SmartPlanner::plan(st,ft,pr,s); CHECK(s.correctionCount==0,"no corrections on a clean sound"); }
  { printf("D) dark mix (5k-15k 6 dB low): known source boosts a shelf, unclear source never boosts\n"); AnalyzeSolution s,u; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::FullMixMaster;
    auto st=make(pr.profile,[](double f){return -6.0/(1.0+std::exp(-3.0*std::log2(f/4500.0)));});
    SmartPlanner::plan(st,ft,pr,s); pr.unclear=true; SmartPlanner::plan(st,ft,pr,u);
    bool boost=false; for(int i=0;i<s.correctionCount;i++) if(s.corrections[i].kind==CorrectionKind::Tonal && s.corrections[i].gainDb>0) boost=true;
    bool boostU=false; for(int i=0;i<u.correctionCount;i++) if(u.corrections[i].gainDb>0 && (u.corrections[i].kind==CorrectionKind::Tonal||u.corrections[i].kind==CorrectionKind::Resonance)) boostU=true;
    printf("  known: %d corrections, unclear: %d\n",s.correctionCount,u.correctionCount);
    CHECK(boost,"known source: high-shelf boost"); CHECK(!boostU,"unclear source: no boost"); }
  { printf("E) limited master: gentle caps\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::FullMixMaster; pr.mastered=true;
    auto st=make(pr.profile,[](double f){return gauss(f,240,0.5,8)+gauss(f,310,0.07,12);}); SmartPlanner::plan(st,ft,pr,s);
    double mx=0; for(int i=0;i<s.correctionCount;i++) if(s.corrections[i].kind==CorrectionKind::Tonal) mx=std::max(mx,std::abs(s.corrections[i].gainDb));
    double mr=0; for(int i=0;i<s.correctionCount;i++) if(s.corrections[i].kind==CorrectionKind::Resonance) mr=std::max(mr,std::abs(s.corrections[i].gainDb));
    printf("  max tonal %.1f  max resonance %.1f\n",mx,mr); CHECK(mx<=1.81,"tonal cut <= 1.8 dB"); CHECK(mr<=3.01,"resonance cut <= 3 dB"); }
  { printf("F) kick: sub-heavy source is NOT treated as rumble; dark highs are normal\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::Kick; ft.ttRatioOverallDb=3.6; ft.crestFactorDb=16.5; ft.erbShare={0.4,0.4,0.09,0.06,0.04,0.01};
    auto st=make(pr.profile,[](double){return 0.0;}); SmartPlanner::plan(st,ft,pr,s); CHECK(s.correctionCount==0,"clean kick, no corrections"); }
  { printf("G) vocal with sibilance that only peaks (7.2k, Tonal stream) and a boom on kick notes (68 Hz, Transient stream)\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::FullMixMaster; ft.subSideToMidDb=-30;
    auto st=make(pr.profile,[](double){return 0.0;});
    for(size_t i=0;i<256;i++){ double f=SmartPlanner::binFreq(i); st.p90[i]+=gauss(f,7200,0.12,9)+gauss(f,68,0.12,8); st.nP90[i]+=gauss(f,7200,0.12,9); st.tP90[i]+=gauss(f,68,0.12,8); }
    SmartPlanner::plan(st,ft,pr,s); printf("  corrections=%d\n",s.correctionCount);
    const AnalyzeCorrection* a=find(s,CorrectionKind::Dynamic,7200,0.25); const AnalyzeCorrection* b=find(s,CorrectionKind::Dynamic,68,0.3);
    CHECK(a!=nullptr,"dynamic band near 7.2 kHz"); CHECK(a&&a->variant==0,"... on the Tonal stream"); CHECK(a&&a->gainDb<=-1.5&&a->gainDb>=-6.0,"... range 1.5..6 dB");
    CHECK(b!=nullptr,"dynamic band near 68 Hz"); CHECK(b&&b->variant==1,"... on the Transient stream");
    bool bandOk=false; if(a){ const auto& bp=s.bands[a->bandIndex]; bandOk=bp.dynTonalEnabled&&bp.dynTonalThreshAuto&&bp.baseTonalGainDb==0.0&&bp.dynTonalAttackMs>0&&!bp.dynTransEnabled; } CHECK(bandOk,"band plan: Tonal dynamics on, Auto threshold, no static gain");
    CHECK(s.correctionCount<=kPlanBands,"band budget respected"); }
  { printf("H) the same sound with steady levels: no dynamic corrections; Rapid / unclear / mastered: none either\n"); AnalyzeSolution s; SmartPlanner::Params pr; pr.profile=AnalyzeProfile::FullMixMaster;
    auto st=make(pr.profile,[](double){return 0.0;}); SmartPlanner::plan(st,ft,pr,s); int n=0; for(int i=0;i<s.correctionCount;i++) if(s.corrections[i].kind==CorrectionKind::Dynamic) ++n; CHECK(n==0,"steady sound: none");
    auto st2=make(pr.profile,[](double){return 0.0;}); for(size_t i=0;i<256;i++){ double f=SmartPlanner::binFreq(i); st2.p90[i]+=gauss(f,7200,0.12,9); st2.nP90[i]+=gauss(f,7200,0.12,9); }
    for(int m=0;m<3;m++){ AnalyzeSolution q; SmartPlanner::Params p2=pr; if(m==0)p2.allowDynamic=false; if(m==1)p2.unclear=true; if(m==2)p2.mastered=true; SmartPlanner::plan(st2,ft,p2,q);
      int k=0; for(int i=0;i<q.correctionCount;i++) if(q.corrections[i].kind==CorrectionKind::Dynamic) ++k; CHECK(k==0,m==0?"Rapid (allowDynamic off): none":m==1?"unclear source: none":"limited master: none"); } }
  printf(fails?"\nFAILED %d\n":"\nALL PASSED\n",fails); return fails;
}
