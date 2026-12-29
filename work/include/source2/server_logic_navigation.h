#pragma once
// src: RTTI .?AVCLogicNavigation@@ in server.dll; schema CLogicNavigation 0x450, base CLogicalEntity; data description
//      server.dll:0x879540; public Source SDK game/server/logic_navigation.cpp.
#include <stddef.h>
#include <string.h>

#include "gameentitysystem.h"
#include "server_entities.h"
#include "server_world_gamesystem.h"

// src: public Source SDK utlvector.h CUtlVector::Find
inline int FindListener(const CUtlVectorEntityListeners<IEntityListener*>& listeners, IEntityListener* const& pListener) {
    for (int i = 0; i < listeners.Count(); ++i) {
        if (listeners.m_Memory.m_pMemory[i] == pListener)
            return i;
    }
    return -1;
}

// src: public Source SDK entitylist.cpp CGlobalEntityList::RemoveListenerEntity, over CUtlVector::FindAndRemove
inline void RemoveListenerEntity(CGameEntitySystem* pSystem, IEntityListener* pListener) {
    CUtlVectorEntityListeners<IEntityListener*>& listeners = pSystem->m_Listeners;
    int nFound = FindListener(listeners, pListener);
    if (nFound == -1)
        return;
    int nToMove = listeners.m_Size - nFound - 1;
    if (nToMove > 0)
        memmove(&listeners.m_Memory.m_pMemory[nFound], &listeners.m_Memory.m_pMemory[nFound + 1], nToMove * sizeof(IEntityListener*));
    --listeners.m_Size;
}

class CLogicNavigation : public CLogicalEntity, public IEntityListener {
public:
    void TurnOff();
    void UpdateOnRemove(); // vtable slot 10: server.dll:0x879a60
    void UpdateNavProperties();                // server.dll:0x879ba0; guess: name (public Source SDK UpdateProperty)
    void InputTurnOff(inputdata_t& inputdata); // server.dll:0x879380 (data description 0x879540)

    bool m_isOn;           // +0x448
    int32_t m_navProperty; // +0x44c
};
static_assert(offsetof(CLogicNavigation, m_isOn) == 0x448, "CLogicNavigation::m_isOn");
static_assert(offsetof(CLogicNavigation, m_navProperty) == 0x44c, "CLogicNavigation::m_navProperty");
static_assert(sizeof(CLogicNavigation) == 0x450, "CLogicNavigation size");

inline void CLogicNavigation::TurnOff() {
    if (!m_isOn)
        return;
    CGameEntitySystem* pEntitySystem = g_pWorldEntitySystem;
    m_isOn = false;
    RemoveListenerEntity(pEntitySystem, this);
    UpdateNavProperties();
}
