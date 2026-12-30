#pragma once
// src: RTTI (.?AVCDefaultResponseSystem@@, bases CAutoGameSystem +0x00, IGameSystem +0x00, IResponseSystem +0x10);
//      disasm server.dll:0x6eb780 (Shutdown, 86 B), 0x6eb7e0 (GameInit, 661 B);
//      str ("-rr_allow_reload", "scripts/talker/response_rules.txt",
//           "CDefaultResponseSystem::Init() was called twice! Deleting old system at @%p\n",
//           "We have %d instanced response systems, an obsolete feature not supported by RR2.\n").
// Canonical Source 2 server CDefaultResponseSystem header.

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/interfaces/ifilesystem.h"
#include "source2/iresponse_system.h"
#include "source2/loop_mode_game_class.h"
#include "source2/response_system.h"
#include "source2/schemalib_p20.h"
#include "source2/tier0_commandline.h"
#include "source2/tier1/utldict.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern IFileSystem* filesystem;                             // src: server.dll:0x12b5f90
extern CUtlVector<IGameSystem*> g_DeferredGameInitSystems;  // src: server.dll:0x1277c28; guess: name

class CDefaultResponseSystem : public CAutoGameSystem, public IResponseSystem {
public:
    void Shutdown() override;                        // slot 2 (+0x10): server.dll:0x6eb780 (86 B)
    void GameInit(const EventGameInit_t& msg) override; // slot 3 (+0x18): server.dll:0x6eb7e0 (661 B)

    void* m_pReserved18;                             // +0x18 guess: name
    CResponseSystem* m_pResponseSystem;              // +0x20
    CUtlDict<void*, int> m_InstancedSystems;         // +0x28..+0x58
    CResponseSystemLogger* m_pResponseLogger;        // +0x58
    CUtlString m_strScriptFile;                      // +0x60
    CResponseSystem* m_pCachedResponseSystem;        // +0x68
};
static_assert(offsetof(CDefaultResponseSystem, m_pResponseSystem) == 0x20, "CDefaultResponseSystem::m_pResponseSystem");
static_assert(offsetof(CDefaultResponseSystem, m_InstancedSystems) == 0x28, "CDefaultResponseSystem::m_InstancedSystems");
static_assert(offsetof(CDefaultResponseSystem, m_pResponseLogger) == 0x58, "CDefaultResponseSystem::m_pResponseLogger");
static_assert(offsetof(CDefaultResponseSystem, m_strScriptFile) == 0x60, "CDefaultResponseSystem::m_strScriptFile");
static_assert(offsetof(CDefaultResponseSystem, m_pCachedResponseSystem) == 0x68, "CDefaultResponseSystem::m_pCachedResponseSystem");
