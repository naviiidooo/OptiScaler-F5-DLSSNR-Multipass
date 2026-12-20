#include "../OptiScaler/shaders/dlssnr/DlssNr_HdrComposition.h"
#include <cmath>
#include <cstdio>
#include <stdexcept>

static void expect(bool ok, const char* message)
{
    if (!ok)
        throw std::runtime_error(message);
}

int main()
{
    const auto hdr = DlssNrHdrComposition::EffectiveStrengths(2.0f, 1.1f, true);
    expect(hdr.detail == 1.0f && hdr.colour == 1.0f && hdr.limited,
           "linear HDR must cap detail and colour extrapolation at 1.0");

    const auto hdrNormal = DlssNrHdrComposition::EffectiveStrengths(0.75f, 0.9f, true);
    expect(hdrNormal.detail == 0.75f && hdrNormal.colour == 0.9f && !hdrNormal.limited,
           "linear HDR strengths at or below 1.0 must remain unchanged");

    const auto sdr = DlssNrHdrComposition::EffectiveStrengths(2.0f, 1.1f, false);
    expect(sdr.detail == 2.0f && sdr.colour == 1.1f && !sdr.limited,
           "tone-mapped frames must retain the user's configured strengths");

    const auto hdrIdentity = DlssNrHdrComposition::EffectiveStrengths(1.0f, 1.0f, true);
    expect(hdrIdentity.detail == 1.0f && hdrIdentity.colour == 1.0f && !hdrIdentity.limited,
           "the neutral HDR settings must remain bit-identical");

    std::puts("PASS: linear-HDR composition limits extrapolation; tone-mapped strengths are unchanged");
    return 0;
}
