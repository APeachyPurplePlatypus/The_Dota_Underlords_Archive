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
#include "iresponse_system.h"

using DefaultResponseSystemStaticFactory = CGameSystemStaticFactory<CDefaultResponseSystem, IResponseSystem>;
static_assert(offsetof(DefaultResponseSystemStaticFactory, m_pStaticSystem) == 0x18, "CGameSystemStaticFactory::m_pStaticSystem");
