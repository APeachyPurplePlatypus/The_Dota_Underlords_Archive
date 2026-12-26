// src: RTTI (.?AVCInfoSpawnGroupLandmark@@, server.dll:0x3ae000, 164 B)
#include <cstdint>

struct CNodeParent_3ae000 {
    uint64_t m_aParentFields[8];
    void* m_pOwner;
};

struct CSceneNode_3ae000 {
    uint64_t m_aNodeFields[10];
    CNodeParent_3ae000* m_pParent;
};

struct CSpawnGroupInfo_3ae000 {
    uint64_t m_aInfoFields[0x42];
    void* m_pFilter;
};
static_assert(__builtin_offsetof(CSpawnGroupInfo_3ae000, m_pFilter) == 0x210, "filter");

class CSpawnGroupProvider_3ae000 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual CSpawnGroupInfo_3ae000* GetGroupInfo(); // +0x48 (slot 9)
};

struct CComponentWrapper_3ae000 {
    uint64_t m_nField00;
    CSpawnGroupProvider_3ae000* m_pProvider;
};

struct CClassDesc_3ae000 {
    uint64_t m_aDescFields[11];
    uint16_t* m_pComponentOffsets;
};
static_assert(__builtin_offsetof(CClassDesc_3ae000, m_pComponentOffsets) == 0x58, "offsets");

struct CEntityIdentity_3ae000 {
    uint8_t* m_pEntityBase;
    CClassDesc_3ae000* m_pClassDesc;
};

extern int32_t g_nComponentSlotIndex_3ae000;

class CInfoSpawnGroupLandmark_3ae000 {
public:
    uint64_t m_aPreIdFields[2];
    CEntityIdentity_3ae000* m_pIdentity;
    uint32_t m_aMidFields1[0x54];
    uint32_t m_nTransmitFlags;
    uint32_t m_aMidFields2[0xd];
    CSceneNode_3ae000* m_pSceneNode;
    uint32_t m_aMidFields3[0x5e];
    uint32_t m_nStateFlags;
    uint32_t m_aMidFields4[6];
    uint32_t m_nLandmarkFlags;

    uint32_t EvaluateTransmitState();
};
static_assert(__builtin_offsetof(CInfoSpawnGroupLandmark_3ae000, m_pIdentity) == 0x10, "id");
static_assert(__builtin_offsetof(CInfoSpawnGroupLandmark_3ae000, m_nTransmitFlags) == 0x168, "xmit");
static_assert(__builtin_offsetof(CInfoSpawnGroupLandmark_3ae000, m_pSceneNode) == 0x1a0, "node");

static CComponentWrapper_3ae000* GetSpawnGroupComponent_3ae000(CEntityIdentity_3ae000* pId) {
    if (pId->m_pEntityBase) {
        uint16_t nOff = pId->m_pClassDesc->m_pComponentOffsets[g_nComponentSlotIndex_3ae000];
        if (nOff != 0xffffu) {
            return *reinterpret_cast<CComponentWrapper_3ae000**>(pId->m_pEntityBase + nOff);
        }
    }
    return nullptr;
}

uint32_t CInfoSpawnGroupLandmark_3ae000::EvaluateTransmitState() {
    if (static_cast<bool>((m_nStateFlags >> 5) & 1u)) {
        CNodeParent_3ae000* pParent = m_pSceneNode->m_pParent;
        if (!pParent || !pParent->m_pOwner) {
            m_nTransmitFlags = (m_nTransmitFlags & 0xffffffebu) | 8u;
            return m_nTransmitFlags;
        }
    }
    if (!static_cast<bool>((m_nLandmarkFlags >> 7) & 1u)) {
        CComponentWrapper_3ae000* pComp = GetSpawnGroupComponent_3ae000(m_pIdentity);
        CSpawnGroupInfo_3ae000* pInfo = pComp->m_pProvider->GetGroupInfo();
        if (!pInfo || !pInfo->m_pFilter) {
            m_nTransmitFlags = (m_nTransmitFlags & 0xffffffebu) | 8u;
            return m_nTransmitFlags;
        }
    }
    return 0;
}
