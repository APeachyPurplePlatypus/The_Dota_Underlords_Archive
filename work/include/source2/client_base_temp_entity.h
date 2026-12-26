#pragma once
// src: RTTI (client.dll: CBaseTempEntity : CUtlSlot at +8, 26 CTE* classes); str "CBaseTempEntity::StaticInitTempEnts()" (client.dll:0x77815d).
#include <stddef.h>

#include "source2/interfaces/igameeventsystem.h"
#include "source2/tier1/utlsignalslot.h"

class CBaseTempEntity : public CUtlSlot {
public:
    virtual ~CBaseTempEntity();
    virtual void Dispatch(IRecipientFilter* pFilter); // slot 1 (+0x08): plays the own message at +0x48 (client.dll:0x8ce860, 0x8d0190); guess: name, as in the server class
    virtual void Init();     // slot 2 (+0x10): called for the whole list by StaticInitTempEnts (client.dll:0x77817c)
    virtual void Shutdown(); // slot 3 (+0x18): called for the whole list at 0x7780b8; guess: name

    CBaseTempEntity* m_pNext; // +0x40, the list at client.dll:0x118f6d8
};
static_assert(offsetof(CBaseTempEntity, m_pNext) == 0x40, "CBaseTempEntity::m_pNext");

class CTEBaseBeam : public CBaseTempEntity {};
