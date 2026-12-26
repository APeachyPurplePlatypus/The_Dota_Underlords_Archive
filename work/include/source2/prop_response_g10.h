#pragma once
// src: RTTI (.?AVCPropData@@, .?AV?$CGameSystemStaticFactory@VCDefaultResponseSystem@@VIResponseSystem@@@@);
//      disasm server.dll:0x6e4510 (81 B) / 0x71c400 (44 B),
//             client.dll:0x5d8440 (81 B) / 0x60bd80 (44 B).
// Source 2 CPropData::Shutdown (reuses frozen tier1/kv3.h read-only) &
// CGameSystemStaticFactory<CDefaultResponseSystem, IResponseSystem>::DestroyGameSystem
// (forward-declares CDefaultResponseSystem only, 0 ODR overlap with client_default_response_system.h).

#include "gamesystem_static_factory.h"
#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "tier0_memalloc.h"
#include "tier1/kv3.h"

// ---- CPropData (81 B x2) ----
class CPropData {
public:
    virtual ~CPropData();
    uint8_t m_OpaquePrefix[0x10]; // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque CPropData base fields before m_pKV (+0x18)
    KeyValues3* m_pKV;            // +0x18

    virtual void Shutdown();
};
static_assert(offsetof(CPropData, m_pKV) == 0x18, "CPropData::m_pKV");

// ---- CGameSystemStaticFactory<CDefaultResponseSystem, IResponseSystem> (44 B x2) ----
class IResponseSystem {
public:
    virtual void Destroy() = 0; // slot 0 (+0x00)
};

class CDefaultResponseSystem;

class IResponseSystemHost {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual IResponseSystem* GetDefaultResponseSystem() = 0; // slot 13 (+0x68)
};

extern IResponseSystemHost* g_pResponseSystemHost;
extern IResponseSystem* g_pResponseSystem;

using DefaultResponseSystemStaticFactory = CGameSystemStaticFactory<CDefaultResponseSystem, IResponseSystem>;
static_assert(offsetof(DefaultResponseSystemStaticFactory, m_pStaticSystem) == 0x18, "CGameSystemStaticFactory::m_pStaticSystem");
