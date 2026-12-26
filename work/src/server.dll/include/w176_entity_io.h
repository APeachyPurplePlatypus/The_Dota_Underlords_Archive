#pragma once
// The entity I/O model this header used to declare (variant with Clear() in the destructor, 40-byte output, typed
// output template, input argument) is the shared work/include/source2/entity_io.h / variant.h now (rt1, 2026-11-29:
// one declaration; the copy that lived here named the input argument `InputData_t` only to avoid a clash with
// server_fog.h, and that name has no evidence in the build). Include a base-entity header first, as before.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/entity_io.h"
