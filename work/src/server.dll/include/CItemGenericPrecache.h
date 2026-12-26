#pragma once
// src: RTTI (.?AVCItemGeneric@@ in server.dll); virtual slots from server.dll:0x870d30 disasm
// (GetParticleEffectName = slot 253 +0x7e8, AnimSlot220 = +0x6e0).
// Partial CItemGeneric declaration for Precache only (the full layout is in
// work/include/source2/server_item_generic.h, which carries no virtual slots past CBaseAnimating).
#include "../../../include/source2/server_simple_physics_prop.h"

class CItemGeneric : public CBaseAnimating {
public:
    virtual void Ig232(); virtual void Ig233(); virtual void Ig234(); virtual void Ig235(); virtual void Ig236();
    virtual void Ig237(); virtual void Ig238(); virtual void Ig239(); virtual void Ig240(); virtual void Ig241();
    virtual void Ig242(); virtual void Ig243(); virtual void Ig244(); virtual void Ig245(); virtual void Ig246();
    virtual void Ig247(); virtual void Ig248(); virtual void Ig249(); virtual void Ig250(); virtual void Ig251();
    virtual void Ig252();
    virtual const char* GetParticleEffectName(); // slot 253 (+0x7e8)

    void Precache(CSimplePropPrecacheCtx* pCtx);
};
