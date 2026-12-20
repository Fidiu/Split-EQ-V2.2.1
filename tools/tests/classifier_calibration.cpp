#include "DSP/SmartAnalyzeEngine.h"
#include <cstdio>
#include <random>
using namespace fidiu;
struct P{AnalyzeProfile p; double e[6]; double tt,crest,att,side,flux,peak;};
#include "protos.inc"
int main(){
  static const double sg[6]={0.11,0.12,0.11,0.13,0.11,0.11};
  std::mt19937 rng(7); std::normal_distribution<double> nd(0,1);
  for(double sharp:{0.8,1.2,1.6,2.0}) for(double noise:{0.0,0.5,0.8}){
    // calibration: bins of family-level confidence -> accuracy
    double binN[10]={0},binOk[10]={0}; int tot=0,ok=0; double unc=0;
    for(int i=0;i<16;i++) for(int k=0;k<300;k++){ AnalyzeFeatures f; for(int b=0;b<6;b++) f.erbShare[b]=std::max(0.0,pr[i].e[b]+noise*sg[b]*nd(rng));
        f.ttRatioOverallDb=pr[i].tt+noise*4.8*nd(rng); f.crestFactorDb=pr[i].crest+noise*4.2*nd(rng); f.attackSlope=pr[i].att+noise*0.28*nd(rng); f.broadSideToMidDb=pr[i].side+noise*8.5*nd(rng);
        f.fluxDb=pr[i].flux+noise*2.6*nd(rng); f.peakinessDb=pr[i].peak+noise*2.6*nd(rng);
        std::array<AnalyzeProfile,16> pf; std::array<double,16> p; SmartAnalyzeEngine::classifyProbabilities(f,true,pf,p,sharp);
        double fam[10]={0}; for(int j=0;j<16;j++) fam[SmartPlanner::familyIndex(pf[j])]+=p[j];
        int b=0; for(int j=1;j<10;j++) if(fam[j]>fam[b]) b=j;
        bool good = b==SmartPlanner::familyIndex(pr[i].p); int bin=std::min(9,(int)(fam[b]*10)); binN[bin]++; if(good) binOk[bin]++; tot++; if(good) ok++; if(fam[b]<0.7) unc++; }
    printf("sharp %.1f noise %.1f: family acc %3.0f%%  unclear(<70) %3.0f%%  calib:",sharp,noise,100.0*ok/tot,100.0*unc/tot);
    for(int b=5;b<10;b++) if(binN[b]>20) printf(" [%d0s:%3.0f%% n%d]",b,100*binOk[b]/binN[b],(int)binN[b]); printf("\n"); }
}
