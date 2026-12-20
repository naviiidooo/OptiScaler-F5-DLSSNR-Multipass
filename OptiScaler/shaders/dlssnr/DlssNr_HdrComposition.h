#pragma once

#include <algorithm>

namespace DlssNrHdrComposition
{
struct Strengths
{
    float detail;
    float colour;
    bool limited;
};

// In linear HDR, the model's output is scene-referred and can carry substantial highlight headroom.
// Detail above 1 amplifies the luminance ratio; colour above 1 deliberately pushes chroma past the
// model's own colour. Those extensions can turn small frame-to-frame model differences into visible
// highlight shimmer and colour bloom. Keep the normal model contribution (1.0) but do not extrapolate
// either control on linear-HDR frames. Tone-mapped frames retain the user's requested strengths.
inline Strengths EffectiveStrengths(float detail, float colour, bool linearHdr)
{
    if (!linearHdr)
        return { detail, colour, false };

    const float safeDetail = std::min(detail, 1.0f);
    const float safeColour = std::min(colour, 1.0f);
    return { safeDetail, safeColour, safeDetail != detail || safeColour != colour };
}
} // namespace DlssNrHdrComposition
