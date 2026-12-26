// src: disasm (server.dll:0x437a10, 49 B)
#include <cstdint>

struct CAnimState_437a10 {
    uint64_t m_aPrefix[5];
    float m_flValue;
};
static_assert(__builtin_offsetof(CAnimState_437a10, m_flValue) == 0x28, "val");

struct CSkeletonInstance_437a10 {
    uint64_t m_aPrefix[0x3c0 / 8];
    CAnimState_437a10* m_pAnimState;
};
static_assert(__builtin_offsetof(CSkeletonInstance_437a10, m_pAnimState) == 0x3c0, "anim");

class CGameSceneNode_437a10 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual CSkeletonInstance_437a10* GetSkeletonInstance(); // slot 8 (+0x40)
};

class CEntity_437a10 {
public:
    float GetSceneFloat();
    uint64_t m_aEntityState[0x1a0 / 8];
    CGameSceneNode_437a10* m_pGameSceneNode;
};
static_assert(__builtin_offsetof(CEntity_437a10, m_pGameSceneNode) == 0x1a0, "node");

float CEntity_437a10::GetSceneFloat() {
    CSkeletonInstance_437a10* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    CAnimState_437a10* pState = pSkel ? pSkel->m_pAnimState : nullptr;
    return pState->m_flValue;
}
