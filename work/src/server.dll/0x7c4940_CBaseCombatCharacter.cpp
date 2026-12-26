#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"

// src: guess - slot 287 retains the shared name. It returns the normalized XY projection of slot 288.
Vector CBaseCombatCharacter::EyeDirection3D()
{
    Vector direction = BodyDirection3D();
    direction.z = 0.0f;
    const float length = direction.Length2D();
    if (length != 0.0f)
    {
        const float scale = 1.0f / length;
        direction.x *= scale;
        direction.y *= scale;
    }
    else
    {
        direction.x = direction.y = 0.0f;
    }
    return direction;
}
