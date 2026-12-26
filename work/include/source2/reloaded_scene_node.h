#pragma once
// The record of a scene node whose model was reloaded, kept by CBodyGameSystem (+0x38).
// src: server.dll:0x3e6bd0 (fills one record), 0x3e72f0 (listener), 0x41a490 (move assignment). guess: names of the record and its
//      members.
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_containers.h"
#include "source2/mathlib_types.h"
#include "source2/networkvar.h"
#include "source2/tier1/utlstring.h"

class CBaseEntity;
class CSchemaClassBinding;

// guess: name. A string token that starts at 0 and compares as a class (the operands of the compare of m_name are the other way
// round than those of the handle: 0x41a4d0, 0x41a4b2).
struct SceneNodeName_t : CUtlStringToken {
    SceneNodeName_t(uint32_t nHash = 0) { m_nHashCode = nHash; }
};
inline bool operator!=(const SceneNodeName_t& a, const SceneNodeName_t& b) { return b.m_nHashCode != a.m_nHashCode; }

// src: vtable server.dll:0xc92ef8; members from the data description (server.dll:0x0635b0): m_hOwner +0x08, m_name +0x0c
class CGameSceneNodeHandle {
public:
    typedef CGameSceneNodeHandle ThisClass;

    CGameSceneNodeHandle() {}
    CGameSceneNodeHandle(const CGameSceneNodeHandle& src) { *this = src; }

    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex);

    // guess: the owner's handle and the node's name as one number
    uint64_t SortKey() const { return (static_cast<uint64_t>(m_name.Get().m_nHashCode) << 32) | m_hOwner.Get().m_Index; }

    CNetworkHandle(CBaseEntity, m_hOwner); // +0x08
    CNetworkVar(SceneNodeName_t, m_name);  // +0x0c
};
static_assert(sizeof(CGameSceneNodeHandle) == 0x10, "CGameSceneNodeHandle size");

// guess: name. The model handle starts empty and takes its value by assignment.
struct ModelHandle_t {
    ModelHandle_t() : m_pModel(nullptr) {}
    ModelHandle_t(const ModelHandle_t& src) : m_pModel(nullptr) { *this = src; }
    ModelHandle_t& operator=(const ModelHandle_t& src) {
        m_pModel = src.m_pModel;
        return *this;
    }
    const void* m_pModel;
};

struct ReloadedSceneNode_t {
    CGameSceneNodeHandle m_hNode;     // +0x00
    ModelHandle_t m_hModel;           // +0x10
    CGameSceneNodeHandle m_hParent;   // +0x18
    uint32_t m_hierarchyAttachName;   // +0x28 (string token hash)
    int32_t m_nHierarchicalDepth;     // +0x2c
    matrix3x4_t m_mLocalTransform;    // +0x30
    CUtlString m_sequenceName;        // +0x60
    bool m_bModelReloaded;            // +0x68

    bool operator<(const ReloadedSceneNode_t& other) const {
        if (m_nHierarchicalDepth < other.m_nHierarchicalDepth)
            return true;
        if (m_nHierarchicalDepth > other.m_nHierarchicalDepth)
            return false;
        return m_hNode.SortKey() < other.m_hNode.SortKey();
    }
};
static_assert(offsetof(ReloadedSceneNode_t, m_mLocalTransform) == 0x30, "ReloadedSceneNode_t::m_mLocalTransform");
static_assert(sizeof(ReloadedSceneNode_t) == 0x70, "ReloadedSceneNode_t size");
