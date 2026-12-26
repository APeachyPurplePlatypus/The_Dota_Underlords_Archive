#pragma once
#include <float.h>
#include "mathlib/vector.h"

// src: schema - navlib Extent, server.dll. Empty bounds match the schema constructor.
struct Extent {
    Vector lo;
    Vector hi;

    Extent() : lo{FLT_MAX, FLT_MAX, FLT_MAX}, hi{-FLT_MAX, -FLT_MAX, -FLT_MAX} {}
};
static_assert(sizeof(Extent) == 0x18, "Extent size");
