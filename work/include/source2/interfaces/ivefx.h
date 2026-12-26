#pragma once
// src: interface "VEngineEffects001" (client.dll:0x118e7b0). Names and order are those of the public Source SDK (public/ivefx.h, IVEfx), which start
//      here after the eleven slots of IAppSystem. Checked in this build: slot 11 (client.dll:0x845576, a name in, an index out) and
//      slot 15 (client.dll:0x84eaa4), slot 12 (client.dll:0x8c7fab: the argument list without the SDK's model). Declared only as far as that;
//      the parameters of slots 13 and 14 are not checked.
#include "iapp_system.h"

struct dlight_t;

class IVEfx : public IAppSystem {
public:
    virtual int Draw_DecalIndexFromName(const char* name) = 0; // slot 11 (+0x58)
    // slot 12 (+0x60). guess: parameter names after the public Source SDK; what stands before the origin there, the model, is missing here
    virtual void DecalShoot(int textureIndex, int entity, const Vector& model_origin, const QAngle& model_angles, const Vector& position,
                            const Vector* saxis, int flags, const Vector* pNormal) = 0;
    virtual void DecalColorShoot() = 0;                        // slot 13, parameters not known
    virtual void PlayerDecalShoot() = 0;                       // slot 14, parameters not known
    virtual dlight_t* CL_AllocDlight(int key) = 0;             // slot 15 (+0x78)
};

extern IVEfx* effects; // src: client.dll:0x118e7b0, public Source SDK name
