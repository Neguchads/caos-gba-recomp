// Custom SDL 3.4 GPU renderer fragment shader. Keep the four 16-byte
// slots synchronized with the host's VideoUniforms buffer.
cbuffer VideoUniforms : register(b0, space3)
{
    float4 color;       // brightness, contrast, saturation, gamma
    float4 detail;      // temperature, vignette, sharpness, anti-dither
    float4 appearance;  // bloom, display effect ID, scaling filter ID, reserved
    float4 dimensions;  // source width/height, drawn width/height, in pixels
};

#ifdef __spirv__
[[vk::combinedImageSampler]]
#endif
Texture2D<float4> framebuffer : register(t0, space2);
#ifdef __spirv__
[[vk::combinedImageSampler]]
#endif
SamplerState framebufferSampler : register(s0, space2);

struct FragmentInput
{
#ifdef __spirv__
    [[vk::location(0)]]
#endif
    float4 tint : COLOR0;
#ifdef __spirv__
    [[vk::location(1)]]
#endif
    float2 uv : TEXCOORD0;
};

static const float3 lumaWeights = float3(0.2126, 0.7152, 0.0722);
static const float pi = 3.14159265359;

float4 read_pixel(float2 pixel, float2 size)
{
    pixel = clamp(pixel, 0.0, size - 1.0);
    return framebuffer.SampleLevel(framebufferSampler, (pixel + 0.5) / size, 0.0);
}

float3 linear_rgb(float3 value)
{
    return lerp(value / 12.92, pow((value + 0.055) / 1.055, 2.4),
                step(0.04045, value));
}

float3 display_rgb(float3 value)
{
    value = max(value, 0.0);
    return lerp(value * 12.92, 1.055 * pow(value, 1.0 / 2.4) - 0.055,
                step(0.0031308, value));
}

float4 interpolate_four(float2 low, float2 blend, float2 size, bool linearLight)
{
    float4 a = read_pixel(low, size);
    float4 b = read_pixel(low + float2(1.0, 0.0), size);
    float4 c = read_pixel(low + float2(0.0, 1.0), size);
    float4 d = read_pixel(low + 1.0, size);
    if (linearLight) {
        a.rgb = linear_rgb(a.rgb);
        b.rgb = linear_rgb(b.rgb);
        c.rgb = linear_rgb(c.rgb);
        d.rgb = linear_rgb(d.rgb);
    }
    float4 result = lerp(lerp(a, b, blend.x), lerp(c, d, blend.x), blend.y);
    if (linearLight) result.rgb = display_rgb(result.rgb);
    return result;
}

// Independent reconstruction kernels in the style of Fes' Pixellate,
// Libretro's CC0 Pixel-AA, and Themaister's band-limited/cosine filtering.
// The box integrates the exact upscaled output-pixel footprint. Wider
// kernels shape the crossing with a cubic or cosine curve in linear light.
float4 reconstruct(float2 p, float2 size, float2 footprint, int mode)
{
    float2 width = min(footprint * (mode == 2 ? 1.0 : mode == 3 ? 1.5 : 2.0), 1.0);
    float2 first = floor(p - width * 0.5);
    float2 fraction = saturate((p + width * 0.5 - (first + 1.0)) / width);
    if (mode == 3) fraction = fraction * fraction * (3.0 - 2.0 * fraction);
    if (mode == 4) fraction = 0.5 - 0.5 * cos(pi * fraction);
    return interpolate_four(first, fraction, size, true);
}

bool same_color(float4 a, float4 b)
{
    return all(abs(a - b) < (0.5 / 255.0));
}

float color_distance(float3 a, float3 b)
{
    float3 delta = a - b;
    return abs(dot(delta, lumaWeights)) +
           0.35 * (abs(delta.r - delta.g) + abs(delta.b - delta.g));
}

// A reduced MMPX-style 2x rule set based on the 1:1 slopes described by
// Morgan McGuire and Mara Gagiu (JCGT 10(2), 2021, paper 4). It synthesizes
// a single quadrant without a separate target. The reference intersections
// and long 2:1 slopes are omitted. This is an approximation.
float4 sample_mmpx(float2 p, float2 size)
{
    float2 center = floor(p);
    float2 direction = step(0.5, frac(p)) * 2.0 - 1.0;
    float2 horizontal = float2(direction.x, 0.0);
    float2 vertical = float2(0.0, direction.y);
    float4 middle = read_pixel(center, size);
    float4 side = read_pixel(center + horizontal, size);
    float4 above = read_pixel(center + vertical, size);

    if (!same_color(side, above) || same_color(side, middle) ||
        same_color(side, read_pixel(center - horizontal, size)) ||
        same_color(side, read_pixel(center - vertical, size))) return middle;

    float4 corner = read_pixel(center + direction, size);
    bool middle_is_lighter = dot(middle.rgb, float3(1.0, 1.0, 1.0)) >=
                             dot(side.rgb, float3(1.0, 1.0, 1.0));
    bool connected_middle = same_color(middle, corner) ||
        same_color(middle, read_pixel(center + horizontal - vertical, size)) ||
        same_color(middle, read_pixel(center + vertical - horizontal, size));
    bool preserves_corner = !middle_is_lighter || !same_color(side, corner) ||
        !same_color(middle, read_pixel(center + 2.0 * horizontal, size)) ||
        !same_color(middle, read_pixel(center + 2.0 * vertical, size));
    return (middle_is_lighter || same_color(middle, corner)) &&
           connected_middle && preserves_corner ? side : middle;
}

// Independent arbitrary-scale perimeter smoothing in the style of Lior
// Halphon's OmniScale (SameBoy). This uses a perceptual distance and local
// corner geometry instead of SameBoy's HQnx-derived pattern table.
float4 sample_omni(float2 p, float2 size, float2 footprint)
{
    float2 center = floor(p);
    float2 fromMid = frac(p) - 0.5;
    float2 direction = step(0.0, fromMid) * 2.0 - 1.0;
    float2 horizontal = float2(direction.x, 0.0);
    float2 vertical = float2(0.0, direction.y);
    float4 middle = read_pixel(center, size);
    float4 side = read_pixel(center + horizontal, size);
    float4 above = read_pixel(center + vertical, size);

    float separation = min(color_distance(middle.rgb, side.rgb),
                           color_distance(middle.rgb, above.rgb));
    float agreement = color_distance(side.rgb, above.rgb);
    if (separation <= 0.035 || agreement >= separation * 0.55) return middle;

    float opposite = min(color_distance(side.rgb, read_pixel(center - horizontal, size).rgb),
                         color_distance(above.rgb, read_pixel(center - vertical, size).rgb));
    float confidence = saturate(1.0 - agreement / max(separation, 0.0001));
    confidence *= saturate(opposite / separation);
    float distance = abs(fromMid.x) + abs(fromMid.y);
    float aa = clamp(0.5 * length(footprint), 0.025, 0.3);
    float coverage = confidence * smoothstep(0.62 - aa, 0.62 + aa, distance);
    return lerp(middle, (side + above) * 0.5, coverage);
}

// Independent 3x edge/reverse-AA approximation inspired by Sp00kyFox's
// ScaleFX-Hybrid. Uses a local 3x3 neighborhood rather than ScaleFX's
// multi-pass tags and long edge patterns.
float4 sample_hybrid(float2 p, float2 size)
{
    float2 subpixel = (floor(frac(p) * 3.0) + 0.5) / 3.0 - 0.5;
    float2 center = floor(p);
    float2 horizontal = float2(1.0, 0.0);
    float2 vertical = float2(0.0, 1.0);
    float4 middle = read_pixel(center, size);
    float4 right = read_pixel(center + horizontal, size);
    float4 left = read_pixel(center - horizontal, size);
    float4 down = read_pixel(center + vertical, size);
    float4 up = read_pixel(center - vertical, size);
    if (abs(subpixel.x) > 0.1 && abs(subpixel.y) > 0.1) {
        float4 side = subpixel.x > 0.0 ? right : left;
        float4 above = subpixel.y > 0.0 ? down : up;
        float separation = color_distance(middle.rgb, side.rgb);
        if (separation > 0.04 && color_distance(side.rgb, above.rgb) < separation * 0.25 &&
            color_distance(left.rgb, right.rgb) > 0.03 &&
            color_distance(up.rgb, down.rgb) > 0.03) {
            return lerp(middle, (side + above) * 0.5, 0.85);
        }
    }

    // Bound the reconstruction to the source palette range of this cross.
    float3 lo = min(middle.rgb, min(min(right.rgb, left.rgb), min(down.rgb, up.rgb)));
    float3 hi = max(middle.rgb, max(max(right.rgb, left.rgb), max(down.rgb, up.rgb)));
    float3 horizontalSlope = (right.rgb - left.rgb) *
        (1.0 - smoothstep(0.10, 0.45, color_distance(right.rgb, left.rgb)));
    float3 verticalSlope = (down.rgb - up.rgb) *
        (1.0 - smoothstep(0.10, 0.45, color_distance(down.rgb, up.rgb)));
    middle.rgb = clamp(middle.rgb +
        (horizontalSlope * subpixel.x + verticalSlope * subpixel.y) * 0.45, lo, hi);
    return middle;
}

float4 scale_pixel(float2 p, float2 size, float2 footprint, int mode)
{
    if (mode == 1) {
        float2 between = p - 0.5;
        return interpolate_four(floor(between), frac(between), size, false);
    }
    if (mode >= 2 && mode <= 4) return reconstruct(p, size, footprint, mode);
    if (mode == 5) return sample_mmpx(p, size);
    if (mode == 6) return sample_omni(p, size, footprint);
    if (mode == 7) return sample_hybrid(p, size);
    return read_pixel(floor(p), size);
}

// Recognize alternating 1px checker or stripe patterns rather than
// smoothing general gradients. This is a local GDAPT-style detector.
float3 anti_dither(float3 base, float2 center, float2 size)
{
    float4 middle = read_pixel(center, size);
    float2 x = float2(1.0, 0.0);
    float2 y = float2(0.0, 1.0);
    float4 left = read_pixel(center - x, size);
    float4 right = read_pixel(center + x, size);
    float4 up = read_pixel(center - y, size);
    float4 down = read_pixel(center + y, size);
    bool horizontalPair = same_color(left, right) && !same_color(left, middle);
    bool verticalPair = same_color(up, down) && !same_color(up, middle);
    if (!horizontalPair && !verticalPair) return base;

    float4 a = read_pixel(center - x - y, size);
    float4 b = read_pixel(center + x - y, size);
    float4 c = read_pixel(center - x + y, size);
    float4 d = read_pixel(center + x + y, size);
    bool checker = horizontalPair && verticalPair && same_color(left, up) &&
        same_color(a, middle) && same_color(b, middle) &&
        same_color(c, middle) && same_color(d, middle);
    bool stripesX = horizontalPair && same_color(up, middle) && same_color(down, middle) &&
        same_color(a, left) && same_color(b, left) && same_color(c, left) && same_color(d, left);
    bool stripesY = verticalPair && same_color(left, middle) && same_color(right, middle) &&
        same_color(a, up) && same_color(b, up) && same_color(c, up) && same_color(d, up);
    if (!checker && !stripesX && !stripesY) return base;

    float3 other = (checker || stripesX ? left : up).rgb;
    float edge = color_distance(middle.rgb, other);
    float strength = saturate(detail.w) * (1.0 - smoothstep(0.20, 0.55, edge));
    float3 pair = 0.5 * (linear_rgb(middle.rgb) + linear_rgb(other));
    return display_rgb(lerp(linear_rgb(base), pair, strength));
}

float3 sharpen(float3 base, float2 center, float2 size)
{
    float3 middle = read_pixel(center, size).rgb;
    float3 average = (
        read_pixel(center + float2(-1.0, 0.0), size).rgb +
        read_pixel(center + float2(1.0, 0.0), size).rgb +
        read_pixel(center + float2(0.0, -1.0), size).rgb +
        read_pixel(center + float2(0.0, 1.0), size).rgb) * 0.25;
    return saturate(base + (middle - average) * (0.6 * detail.z));
}

float3 bright_pass(float3 rgb)
{
    float3 light = linear_rgb(rgb);
    return light * smoothstep(0.42, 0.90, dot(light, lumaWeights));
}

// Sparse multi-radius bloom sampled in one draw. This does not implement
// a render-target blur pyramid.
float3 bloom(float3 base, float2 center, float2 size)
{
    float3 glow = 0.0;
    for (int axis = 0; axis < 4; ++axis) {
        float2 direction = axis == 0 ? float2(-1.0, 0.0) :
                           axis == 1 ? float2(1.0, 0.0) :
                           axis == 2 ? float2(0.0, -1.0) : float2(0.0, 1.0);
        glow += bright_pass(read_pixel(center + direction, size).rgb) * 0.10;
        glow += bright_pass(read_pixel(center + direction * 3.0, size).rgb) * 0.06;
        glow += bright_pass(read_pixel(center + direction * 6.0, size).rgb) * 0.03;
    }
    return display_rgb(saturate(linear_rgb(base) + glow * (appearance.x * 0.55)));
}

float3 adjust_color(float3 rgb)
{
    if (all(color == 1.0) && detail.x == 0.0) return rgb;
    float gray = dot(rgb, lumaWeights);
    rgb = lerp(gray.xxx, rgb, color.z);
    rgb = (rgb - 0.5) * color.y + 0.5;
    rgb *= color.x * (1.0 + detail.x * float3(0.20, 0.035, -0.20));
    return pow(saturate(rgb), 1.0 / max(color.w, 0.01));
}

float row_gap(float value, float footprint)
{
    // Smooth periodic line profile tied to the source rows.
    float darkness = 0.5 + 0.5 * cos(2.0 * pi * value);
    return darkness * (1.0 - smoothstep(0.45, 1.0, footprint));
}

float3 display_mask(float3 rgb, float2 p, float2 footprint, int mode)
{
    if (mode == 1) return rgb * (1.0 - 0.28 * row_gap(p.y, footprint.y));
    if (mode == 2) {
        float pixel = floor(p.x / max(footprint.x, 0.0001));
        int phosphor = (int)pixel % 3;
        float3 mask = phosphor == 0 ? float3(1.0, 0.76, 0.76) :
                      phosphor == 1 ? float3(0.76, 1.0, 0.76) : float3(0.76, 0.76, 1.0);
        return rgb * mask * (1.0 - 0.34 * row_gap(p.y, footprint.y));
    }
    if (mode == 3) {
        float gapX = row_gap(p.x, footprint.x);
        float gapY = row_gap(p.y, footprint.y);
        float3 subcell = 0.5 + 0.5 * cos(2.0 * pi *
            (p.x - float3(1.0 / 6.0, 0.5, 5.0 / 6.0)));
        float strength = 1.0 - smoothstep(0.20, 0.34, footprint.x);
        return rgb * (1.0 - 0.15 * max(gapX, gapY)) *
            lerp(1.0, 0.79 + 0.21 * subcell, strength);
    }
    return rgb;
}

float4 main(FragmentInput input) : SV_Target0
{
    float2 size = max(dimensions.xy, 1.0);
    float2 outputSize = max(dimensions.zw, 1.0);
    float2 p = clamp(input.uv * size, 0.0, size - 0.0001);
    float2 footprint = size / outputSize;
    float2 center = floor(p);
    float4 source = scale_pixel(p, size, footprint, (int)appearance.z);
    float3 rgb = source.rgb;
    if (detail.w > 0.0) rgb = anti_dither(rgb, center, size);
    if (detail.z > 0.0) rgb = sharpen(rgb, center, size);
    rgb = adjust_color(rgb);
    if (appearance.x > 0.0) rgb = bloom(rgb, center, size);

    if (detail.y > 0.0) {
        float2 delta = input.uv * 2.0 - 1.0;
        rgb *= 1.0 - detail.y * 0.75 * smoothstep(0.20, 1.80, dot(delta, delta));
    }
    rgb = display_mask(rgb, p, footprint, (int)appearance.y);
    return float4(saturate(rgb), source.a) * input.tint;
}
