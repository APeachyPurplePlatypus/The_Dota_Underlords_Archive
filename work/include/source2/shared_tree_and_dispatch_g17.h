#pragma once
// src: disasm server.dll / client.dll shared listener broadcast & hierarchy depth ops:
//      0x8b7320/0x86fd80 (101 B x2, ch=3, 6 rows),
//      0x8b7390/0x86fdf0 (135 B x2, ch=3, 6 rows),
//      0x3e7610/0x2aa2f0 (81 B x2, 2 rows).
// Canonical Source 2 shared entity listener broadcast & hierarchy depth header.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

class IEntitySingleListener {
public:
    virtual ~IEntitySingleListener();
    virtual void OnNotify(void* pArg) = 0; // slot 1 (+0x08)
};

class IEntityTripleListener {
public:
    virtual ~IEntityTripleListener();
    virtual void OnNotify(void* pArg1, void* pArg2, bool bFlag) = 0; // slot 1 (+0x08)
};

class CEntityListenerRegistry {
public:
    int32_t CollectListeners(IEntitySingleListener** ppOutListeners); // src: server.dll:0x8b7150
    int32_t CollectListeners(IEntityTripleListener** ppOutListeners); // src: server.dll:0x8b7150
    void BroadcastSingle(void* pArg);
    void BroadcastTriple(void* pArg1, void* pArg2, bool bFlag);
};

const CGameSceneNode* ResolveSceneNodeParent(const CGameSceneNodeHandle* pHandle); // src: server.dll:0x755e80

class CSceneNodeHierarchyDepth {
public:
    int32_t CountDepth(const CGameSceneNode* pNode, bool bUseHandle) const;
};
