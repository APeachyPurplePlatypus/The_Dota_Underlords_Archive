// src: RTTI (.?AVC_BasePlayer@@ in client.dll); public Source SDK 2013 c_baseplayer.cpp
//      GetViewModel/GetShadowUseOtherEntity or CalcPlayerView-like helper returning EyePosition,
//      vec3_origin, vec3_angle, vec3_origin (client.dll:0x7b27e0, 189 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include "source2/client_entities.h"

extern QAngle vec3_angle; // src: client.dll:0x111d0c0

class C_BasePlayer_EyeOriginBasis : public C_BasePlayer {
public:
    Vector* CallEyePositionRaw(Vector* pOut) {
        typedef Vector* (*Fn)(C_BasePlayer_EyeOriginBasis*, Vector*);
        return (*reinterpret_cast<Fn* const*>(this))[0x548 / 8](this, pOut);
    }

    // src: guess - outputs eye position, zero origin, zero angle, zero origin (client.dll:0x7b27e0, 189 B)
    void GetEyeOriginAndDefaults(Vector& outOrigin, Vector& outVec2, QAngle& outAngles, Vector& outVec4);
};

// client.dll:0x7b27e0 (189 B)
void C_BasePlayer_EyeOriginBasis::GetEyeOriginAndDefaults(Vector& outOrigin, Vector& outVec2, QAngle& outAngles, Vector& outVec4) {
    Vector tmp;
    outOrigin = *CallEyePositionRaw(&tmp);
    outVec2 = vec3_origin;
    outAngles = vec3_angle;
    outVec4 = vec3_origin;
}
