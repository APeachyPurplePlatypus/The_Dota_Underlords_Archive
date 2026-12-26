// src: RTTI .?AVC_TempEntsSystem@@ (vtable client.dll:0xea5660), .?AVITempEnts@@; public Source SDK itempents.h, tempent.h
#include "source2/tempents_system.h"
#include "source2/resource_strong_handle.h"

// The local temporary entities, client.dll:0x10c8060. guess: the names of the methods, after the public SDK CTempEnts.
class ITempEnts {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual void PhysicsProp(CWeakHandle<CModel> model, uint32_t skin, const Vector* origin, const QAngle* angles, float scale,
                             const Vector* velocity, uint32_t flags, uint32_t effects, int r, int g, int b); // slot 9 (+0x48)
};
extern ITempEnts g_TempEnts;

// client.dll:0x8c1490, slot 1
bool C_TempEntsSystem::SuppressTE(const IRecipientFilter& filter) {
    if (!CanPredict()) {
        return true;
    }
    if (filter.GetRecipientCount() == 0) {
        return true;
    }
    return false;
}

// client.dll:0x8c1f50, slot 25; the argument list is the one of the server class (server.dll:0xa59b40), the scale is not passed on
void C_TempEntsSystem::PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                                   const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                                   uint32_t flags, uint32_t effects, int r, int g, int b) {
    if (!SuppressTE(filter)) {
        ITempEnts* pTempEnts = &g_TempEnts;
        pTempEnts->PhysicsProp(model, skin, origin, angles, 1.0f, velocity, flags, effects, r, g, b);
    }
}
