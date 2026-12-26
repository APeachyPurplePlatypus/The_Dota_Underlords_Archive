// src: RTTI (.?AVCFuncElectrifiedVolume@@, vtable server.dll:0xf51ac8, slot 119 EndTouch);
//      schema (work/schemas/server.dll.json: CFuncElectrifiedVolume 0x690, base CFuncBrush 0x658);
//      server.dll:0x894b90 (258 B, 3 chunks: 0x894b90, 0x894bd2, 0x894c8a)
// Canonical recipe (game area): 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define GAME_DLL
#include "source2/server_func_brush_ent.h"
#include "source2/server_dac_particlemgr.h"

// src: guess - per-touching-entity particle entry stored in CFuncElectrifiedVolume +0x678 (stride 0x10)
struct TouchParticleEffect_t {
    CBaseEntity* m_pEntity;           // +0x00
    ParticleIndex_t m_nParticleIndex; // +0x08
};
static_assert(sizeof(TouchParticleEffect_t) == 0x10, "TouchParticleEffect_t size");

class CFuncElectrifiedVolume : public CFuncBrush {
public:
    void EndTouch(CBaseEntity* pOther) override;
    void DestroyEffect();

    CUtlSymbolLarge m_EffectName = { nullptr };               // +0x658
    CUtlSymbolLarge m_EffectInterpenetrateName = { nullptr }; // +0x660
    CUtlSymbolLarge m_EffectZapName = { nullptr };            // +0x668
    CUtlSymbolLarge m_iszEffectSource = { nullptr };          // +0x670
    CUtlVector<TouchParticleEffect_t> m_vecTouchEffects;      // +0x678
};
static_assert(offsetof(CFuncElectrifiedVolume, m_vecTouchEffects) == 0x678, "CFuncElectrifiedVolume::m_vecTouchEffects");
static_assert(sizeof(CFuncElectrifiedVolume) == 0x690, "CFuncElectrifiedVolume size");

// server.dll:0x8944c0 (206 B, 3 chunks: 0x8944c0, 0x8944df, 0x894583)
void CFuncElectrifiedVolume::DestroyEffect() {
    for (int i = m_vecTouchEffects.Count() - 1; i >= 0; --i) {
        g_pDACParticleManager->DestroyParticle(m_vecTouchEffects[i].m_nParticleIndex, false);
        g_pDACParticleManager->ReleaseParticleIndex(m_vecTouchEffects[i].m_nParticleIndex);
        m_vecTouchEffects.Remove(i);
    }
}

// server.dll:0x894b90 (258 B, 3 chunks: 0x894b90, 0x894bd2, 0x894c8a)
void CFuncElectrifiedVolume::EndTouch(CBaseEntity* pOther) {
    CBaseEntity* pMoveParent = CBaseEntity::SceneNodeOwner(m_pGameSceneNode->m_pParent);
    if (pMoveParent) {
        pMoveParent->EndTouch(pOther);
    }

    for (int i = m_vecTouchEffects.Count() - 1; i >= 0; --i) {
        if (m_vecTouchEffects[i].m_pEntity == pOther) {
            g_pDACParticleManager->DestroyParticle(m_vecTouchEffects[i].m_nParticleIndex, false);
            g_pDACParticleManager->ReleaseParticleIndex(m_vecTouchEffects[i].m_nParticleIndex);
            m_vecTouchEffects.Remove(i);
        }
    }
}
