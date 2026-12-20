// Checks the pan law used by the Widening presets against the REAL processor function (DynamicSplitBand.h): constant power for a mono signal, and the mono-sum loss per pan amount.
#include "DSP/DynamicSplitBand.h"
#include <cstdio>
#include <cmath>
using namespace fidiu;
int main() {
    int fails = 0;
    for (double pan : { 25.0, 45.0, 70.0, -25.0, -45.0, -70.0 }) {
        double l = 1.0, r = 1.0; applyConstantPowerPanWidth(l, r, pan * 0.01, 1.0);
        const double power = l * l + r * r, sumDb = 20.0 * std::log10(std::abs(l + r) / 2.0);
        const bool ok = std::abs(power - 2.0) < 1e-9 && sumDb > -1.0 && (pan > 0 ? r > l : l > r);
        printf("pan %+4.0f %%: L %.3f R %.3f  power %.6f (2.0)  mono sum %+.2f dB  %s\n", pan, l, r, power, sumDb, ok ? "ok" : "FAIL"); if (!ok) ++fails;
    }
    { double l = 1.0, r = 1.0; applyConstantPowerPanWidth(l, r, 0.0, 1.8); const bool ok = std::abs(l - r) < 1e-12 && l < 1.0;   // still L == R (no widening), but the Mid is lowered: Stereo presets must not be used on mono
      printf("mono with Width 180 %%: L %.3f R %.3f (%.1f dB)  %s (Width cannot widen a mono signal and only lowers it)\n", l, r, 20.0 * std::log10(l), ok ? "ok" : "FAIL"); if (!ok) ++fails; }
    { double l = 0.8, r = 0.2; const double s0 = std::abs(l - r); applyConstantPowerPanWidth(l, r, 0.0, 1.5); printf("stereo with Width 150 %%: side %.3f -> %.3f  %s\n", s0 / std::sqrt(2.0), std::abs(l - r) / std::sqrt(2.0), std::abs(l - r) > s0 ? "ok" : "FAIL"); if (!(std::abs(l - r) > s0)) ++fails; }
    printf(fails ? "FAILED %d\n" : "ALL PASSED\n", fails); return fails;
}
