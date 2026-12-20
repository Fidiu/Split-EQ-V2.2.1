#include "DSP/SmartAnalyzeEngine.h"
#include <cstdio>
#include <random>
#include <complex>
#include <functional>
using namespace fidiu;
typedef std::complex<double> C;
static void fft(std::vector<C>& a){ size_t n=a.size(); for(size_t i=1,j=0;i<n;i++){ size_t bit=n>>1; for(;j&bit;bit>>=1) j^=bit; j^=bit; if(i<j) std::swap(a[i],a[j]); }
  for(size_t len=2;len<=n;len<<=1){ double ang=-2*M_PI/len; C wl(cos(ang),sin(ang)); for(size_t i=0;i<n;i+=len){ C w(1); for(size_t j=0;j<len/2;j++){ C u=a[i+j],v=a[i+j+len/2]*w; a[i+j]=u+v; a[i+j+len/2]=u-v; w*=wl; } } } }
struct Spec{ std::array<float,256> d; };
static Spec analyze(const std::vector<double>& x, size_t end, double sr){
  const size_t N=4096; std::vector<C> a(N); for(size_t i=0;i<N;i++){ double w=0.5-0.5*cos(2*M_PI*i/(N-1)); double v=(end>=N)? x[end-N+i]:0; a[i]=v*w*2.0; } fft(a);
  std::vector<double> mag(N/2); for(size_t i=0;i<N/2;i++) mag[i]=std::abs(a[i])/(N/2);
  Spec s; for(size_t i=0;i<256;i++){ double f=10.0*pow(2000.0,i/255.0), nf=10.0*pow(2000.0,std::min(1.0,(i+1)/255.0)); double fo=N/sr; double exact=f*fo, span=(nf-f)*fo; double v;
    auto db=[&](int b){ b=std::clamp(b,1,(int)N/2-1); return 20*log10(mag[b]+1e-6)+18.0; };
    if(span<=1.25){ int b=(int)floor(exact); double t=exact-b; v=db(b)*(1-t)+db(b+1)*t; } else { int b0=std::clamp((int)floor(exact-0.5*span),1,(int)N/2-1), b1=std::clamp((int)ceil(exact+0.5*span),b0,(int)N/2-1); double sq=0; int n=0; for(int b=b0;b<=b1;b++){ sq+=mag[b]*mag[b]; n++; } v=20*log10(sqrt(sq/n)+1e-6)+18.0; }
    v+=4.5*log2(std::max(20.0,f)/1000.0); s.d[i]=(float)std::clamp(v,-72.0,6.0); }
  // light smoothing like the plugin
  Spec o=s; for(int pass=0;pass<2;pass++){ Spec t=o; for(int i=0;i<256;i++){ double sum=0,ws=0; int r=i<75?4:2; for(int k=-r;k<=r;k++){ int j=std::clamp(i+k,0,255); double w=exp(-0.5*k*k/((r*0.55)*(r*0.55))); sum+=t.d[j]*w; ws+=w; } o.d[i]=sum/ws; } }
  return o; }

struct Scenario{ const char* name; std::function<double(double t,std::mt19937&,double&)> gen; };
static double pinkState[7]={0};
static double pink(std::mt19937& r){ static std::normal_distribution<double> nd(0,1); double w=nd(r); double& b0=pinkState[0],&b1=pinkState[1],&b2=pinkState[2],&b3=pinkState[3],&b4=pinkState[4],&b5=pinkState[5],&b6=pinkState[6];
  b0=0.99886*b0+w*0.0555179; b1=0.99332*b1+w*0.0750759; b2=0.96900*b2+w*0.1538520; b3=0.86650*b3+w*0.3104856; b4=0.55000*b4+w*0.5329522; b5=-0.7616*b5-w*0.0168980; double p=b0+b1+b2+b3+b4+b5+b6+w*0.5362; b6=w*0.115926; return p*0.11; }

int main(int argc,char**argv){
  const double sr=48000.0; int mode = argc>1?atoi(argv[1]):1;
  for(int sc=0;sc<4;sc++){
    std::mt19937 rng(5+sc); for(double& v:pinkState) v=0;
    SmartAnalyzeEngine eng; eng.prepare(sr); eng.startCapture(AnalyzeProfile::AutoDetect,false,false,mode);
    const double dur=62.0; size_t total=(size_t)(dur*sr); std::vector<double> x(total);
    double ph1=0,ph2=0,ph3=0; double readyAt=-1; AnalyzeSolution last;
    for(size_t n=0;n<total;n++){ double t=n/sr; double v=0;
      if(sc==0){ v=0.12*pink(rng) + 0.05*sin(2*M_PI*310*t) + 0.06*sin(2*M_PI*22*t) + 0.0; }                  // mix-ish: pink noise + resonance 310 + rumble 22
      if(sc==1){ double note=(fmod(t,2.0)<1.0)?55.0:73.4; ph1+=2*M_PI*note/sr; v=0.5*sin(ph1)+0.25*sin(2*ph1)+0.12*sin(3*ph1)+0.05*sin(4*ph1); }      // bass notes
      if(sc==2){ v=0.0; double ph=fmod(t,0.5); double env=exp(-ph*40); ph1+=2*M_PI*(50+80*exp(-ph*30))/sr; v=0.9*sin(ph1)*env + 0.02*pink(rng); }  // kick
      if(sc==3){ ph1+=2*M_PI*220/sr; ph2+=2*M_PI*277/sr; ph3+=2*M_PI*330/sr; v=0.15*(sin(ph1)+0.5*sin(2*ph1)+sin(ph2)+0.5*sin(2*ph2)+sin(ph3)+0.5*sin(2*ph3))*(0.8+0.2*sin(2*M_PI*0.2*t)); }  // pad-ish chord
      x[n]=v;
      double isTrans = (sc==2)?0.9:0.1; eng.processSample(isTrans*v,isTrans*v,(1-isTrans)*v,(1-isTrans)*v);
      if(n%800==799){ Spec s=analyze(x,n+1,sr); eng.pushSpectrumFrame(s.d,s.d,s.d);
        if(readyAt<0 && eng.consumeAutoReadyTrigger()){ readyAt=t; last=eng.computeSolution(); } }
    }
    if(readyAt<0) last=eng.computeSolution();
    printf("== scenario %d  mode %d  ready at %.1f s  stability %.2f  active %.1f\n",sc,mode,readyAt,eng.getStability01(),eng.getActiveSeconds());
    printf("   profile=%s conf=%d unclear=%d mastered=%d  cands:",getAnalyzeProfileName(last.appliedProfile,false),last.confidencePct,last.unclearSource,last.mastered);
    for(auto&c:last.candidates) printf(" %s %d%%",getAnalyzeProfileName(c.profile,false),c.pct); printf("\n");
    printf("   corrections %d  dev %.2f -> %.2f\n",last.correctionCount,last.deviationBeforeDb,last.deviationAfterDb);
    for(int i=0;i<last.correctionCount;i++){auto&c=last.corrections[i]; printf("     band%d kind=%d f=%.0f g=%.1f q=%.1f dev=%.1f\n",c.bandIndex,(int)c.kind,c.freqHz,c.gainDb,c.q,c.deviationDb);} }
}
