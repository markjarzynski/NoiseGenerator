#ifndef UTIL_H
#define UTIL_H

#include "float2.h"
#include "float3.h"

#include <math.h>

double frac( double m )
{
    double i;
    return modf(m, &i);
}

float frac( float m )
{
    double i;
    return (float) modf(m, &i);
}

float2 frac( float2 m )
{
    return float2( frac(m.x), frac(m.y) );
}

float3 frac( float3 m )
{
    return float3( frac(m.x), frac(m.y), frac(m.z) );
}

float min(float a, float b)
{
    return a < b ? a : b;
}

float max(float a, float b)
{
    return a > b ? a : b;
}

float2 min(float2 a, float2 b)
{
    return float2(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y);
}

float2 max(float2 a, float2 b)
{
    return float2(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y);
}

float3 min(float3 a, float3 b)
{
    return float3(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z);
}

float3 max(float3 a, float3 b)
{
    return float3(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z);
}

float clamp(float x, float minval = 0.f, float maxval = 1.f)
{
    return min(max(x, minval), maxval);
}

float2 clamp(float2 x, float2 minval = {0.f}, float2 maxval = {1.f})
{
    return min(max(x, minval), maxval);
}

float smoothstep(float a, float b, float x)
{
    x = clamp((x - a) / (b - a), 0.f, 1.f);
    return x;

    return x * x * (3.f - 2.f * x);
}

float2 smoothstep(float2 a, float2 b, float2 x)
{
    x = clamp((x - a) / (b - a), 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

float lerp(float a, float b, float x)
{
    //return a + x * (b - a);
    return (1.f - x) * a + x * b;
}

float2 lerp(float2 a, float2 b, float2 x)
{
    //return a + x * (b - a);
    return (1.f - x) * a + x * b;
}

float2 floor(float2 x)
{
    return float2(floorf(x.x), floorf(x.y));
}

float3 floor(float3 x)
{
    return float3(floorf(x.x), floorf(x.y), floorf(x.z));
}

// glsl mod
float mod(float x, float y)
{
    return x - y * floorf(x / y);
}

float2 mod(float2 x, float y)
{
    return x - y * floor(x / y);
}

float3 mod(float3 x, float y)
{
    return x - y * floor(x / y);}

float step(float edge, float x)
{
    return x < edge ? 0.f : 1.f;
}

float2 cos(float2 x)
{
    return float2(cosf(x.x), cosf(x.y));
}

float3 cos(float3 x)
{
    return float3(cosf(x.x), cosf(x.y), cosf(x.z));
}

float2 sin(float2 x)
{
    return float2(sinf(x.x), sinf(x.y));
}

float3 sin(float3 x)
{
    return float3(sinf(x.x), sinf(x.y), sinf(x.z));
}

#endif
