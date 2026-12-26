// src: str "CUtlBlockMemory<class Vector2D,int>::ChangeSize" (client.dll 0x8cdfe0, 401 B, 3-chunk chain),
//      str "CUtlBlockMemory overflow!\n", utlblockmemory.h:0x119. Area recipe: game (14.29.30037 valve /d2OptimizeMagicStatics-).
#include "include/utlblockmemory.h"

// Own declaration: the shared mathlib_types.h declares Vector2D as a struct, but the shipped
// ChangeSize name string reads "class Vector2D" (src: RTTI Vector2D, public/mathlib/vector2d.h).
class Vector2D {
public:
    float x, y;
};

template void CUtlBlockMemory<Vector2D, int>::ChangeSize(int);
