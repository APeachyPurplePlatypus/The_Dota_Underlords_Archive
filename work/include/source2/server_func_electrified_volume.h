#pragma once
// src: RTTI (.?AVCFuncElectrifiedVolume@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncElectrifiedVolume 0x690 [1 field: m_EffectName +0x658], base CFuncBrush 0x658);
//      reads server_func_brush_ent.h read-only.
// Standalone Source 2 server CFuncElectrifiedVolume header.

#include <stddef.h>
#include <stdint.h>

#include "server_func_brush_ent.h"

void Server_ElectrifiedBaseUpdateOnRemove(CBaseEntity* pSelf);                           // src: server.dll:0x7d5ab0

// ---- CFuncElectrifiedVolume (schema server.dll.json: sizeof 0x690, 1 field, base CFuncBrush 0x658) ----
class CFuncElectrifiedVolume : public CFuncBrush {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void DestroyEffect();  // src: server.dll:0x8944c0
    bool CreateVPhysics() override; // server.dll:0x895200 (745 B)
    void Precache(struct CEntityPrecacheContext* pContext); // server.dll:0x895610 (392 B, slot 5)
    void UpdateOnRemove(); // server.dll:0x8954f0 (27 B)

    CUtlSymbolLarge m_EffectName = { nullptr };                  // +0x658
    CUtlSymbolLarge m_EffectInterpenetrateName = { nullptr };    // +0x660
    CUtlSymbolLarge m_EffectZapName = { nullptr };               // +0x668
    CUtlSymbolLarge m_iszEffectSource = { nullptr };             // +0x670
    CUtlVector<CBaseHandle> m_vecTouchingEntities; // guess: element type (touch list)
    //         // +0x678..+0x690
};
static_assert(offsetof(CFuncElectrifiedVolume, m_EffectName) == 0x658, "CFuncElectrifiedVolume::m_EffectName");
static_assert(offsetof(CFuncElectrifiedVolume, m_vecTouchingEntities) == 0x678, "CFuncElectrifiedVolume::m_vecTouchingEntities");
static_assert(sizeof(CFuncElectrifiedVolume) == 0x690, "CFuncElectrifiedVolume size");
