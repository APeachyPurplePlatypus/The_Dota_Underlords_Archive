// src: public Source SDK mathlib/vector2d.h + tier1/utlvector.h;
//      disasm server.dll:0xa4a530..0xa4a727 (503 B, 6 chunks), called by navlib 0xa28250.
//      Vector2D is defined locally with the SDK copy constructor (mathlib_types.h omits it).
#include "source2/tier1/utlvector.h"

class Vector2D {
public:
    Vector2D() {}
    Vector2D(const Vector2D& other) : x(other.x), y(other.y) {}

    float x;
    float y;
};
static_assert(sizeof(Vector2D) == 8, "Vector2D size");

// server.dll:0xa4a530 (503 B, 6 chunks)
template int CUtlVector<Vector2D>::InsertMultipleBefore(int elem, int num, const Vector2D* pToInsert);
