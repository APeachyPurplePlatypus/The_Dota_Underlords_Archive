#pragma once
// CGameSceneNodeHandle: a scene node named by its owner and its name. Shared by the entity headers (client_entities.h) and the
// physics game system. reloaded_scene_node.h has a form with network variable members: do not include both.
// src: vtable server.dll:0xc92ef8, data description server.dll:0x0635b0
#include <stdint.h>
#include "networkvar.h"
#include "tier1_containers.h"

struct CGameSceneNodeHandle {
    CGameSceneNodeHandle() : m_hOwner(), m_name(0) {}
    CGameSceneNodeHandle(const CGameSceneNodeHandle& other); // expanded in server.dll:0x411950

    virtual void HandleSlot0(); // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex); // slot 1, src: server.dll:0x755fe0, 0x75b3a1
    virtual void OnChanged(); // slot 2, called after both members are set (server.dll:0x75b3e1); guess: name

    class CGameSceneNode* Get() const; // src: server.dll:0x755e80 (public SDK name)
    CBaseHandle m_hOwner;     // +0x08
    CUtlStringToken m_name;   // +0x0c
};
static_assert(sizeof(CGameSceneNodeHandle) == 0x10, "CGameSceneNodeHandle size");
