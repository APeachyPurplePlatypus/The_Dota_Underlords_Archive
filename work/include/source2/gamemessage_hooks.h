#pragma once
// src: RTTI (.?AVIGameMessageDelegateHook@@, .?AV?$CGameMessageDelegateHook@VCUserMessageFade_t@@... in client.dll)
//      disasm client.dll:0x63b270 (CBaseCameraManager::OnGameDeactivate),
//      client.dll:0x8a72c0 (CViewEffects::Shutdown), client.dll:0x70d160 (~CAutoGameMessageHooks)
// Shared Source 2 auto-unregistering game message delegate hook list (inherits CUtlVector).

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlvector.h"

class IGameMessageDelegateHook {
public:
    virtual void UnregisterAndDelete(); // slot 0 (+0x00)
    virtual void MarkShutdown();        // slot 1 (+0x08)
};

// src: guess - auto-shutdown list of IGameMessageDelegateHook* embedded in CBaseCameraManager (+0x50) and CViewEffects (+0x88)
class CAutoGameMessageHooks : public CUtlVector<IGameMessageDelegateHook*> {
public:
    CAutoGameMessageHooks() : m_bShutdown(true) {} // expanded in the CViewEffects accessor (client.dll:0x8a6d90)
    ~CAutoGameMessageHooks();                      // src: client.dll:0x70d160

    void AddHook(IGameMessageDelegateHook* pHook); // src: client.dll:0x70d250 guess: name
    void Shutdown() {
        if (!m_bShutdown) {
            for (int i = 0; i < Count(); ++i) {
                (*this)[i]->MarkShutdown();
                (*this)[i]->UnregisterAndDelete();
            }
            Purge();
            m_bShutdown = true;
        }
    }

    bool m_bShutdown; // +0x18
};
static_assert(offsetof(CAutoGameMessageHooks, m_bShutdown) == 0x18, "CAutoGameMessageHooks::m_bShutdown offset");
static_assert(sizeof(CAutoGameMessageHooks) == 0x20, "CAutoGameMessageHooks size");
