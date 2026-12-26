#pragma once
// src: RTTI (25 unbound client.dll CTE* vtables, slot 2 = DispatchEffect, 81 B);
//      disasm client.dll:0x8c68d0 (CTEArmorRicochet), 0x8c6ed0 (CTEBeamEntPoint)..0x8d21e0 (CTEWorldDecal).
// Standalone C_BaseTempEntity dispatch helper (keeps tempents_system.h and client_entities.h read-only).

#include <stdint.h>

struct IClientTempEntityUnknown {
    virtual void v0();
};

struct IClientTempEntityNetworkable {
    virtual void Release();
};

struct CBaseTempEntityDispatchDesc {
    void* m_pEntity;
    void (*m_pfnCallback)(void*, void*);
};

class ITempEntsSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void DispatchTempEntity(IClientTempEntityNetworkable* pNet, const CBaseTempEntityDispatchDesc* pDesc, void* pFilter, int nFlags); // slot 12 (+0x60)
};

extern ITempEntsSystem* g_pTempEnts;
extern void* g_pTempEntFilter;

void* GetTempEntityPayload(void* pSelf);
