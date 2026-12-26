// src: RTTI (.?AVCLogicNavigation@@, server.dll:0x879b20, 127 B)
#define GAME_DLL
#include "source2/networkvar.h"

struct CEntityIdentity_879b20 {
    uint64_t m_aPrefix[3];
    const char* m_pName;
    bool NameMatches(const char* pszName) const;
};

class CBaseEntity_879b20 {
public:
    using ThisClass = CBaseEntity_879b20;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    uint64_t m_pUnk08;
    CEntityIdentity_879b20* m_pIdentity;
    uint32_t m_aEntityState[(0x414 - 0x18) / 4];
    CNetworkVar(float, m_flNavIgnoreUntilTime);
};
static_assert(offsetof(CBaseEntity_879b20, m_flNavIgnoreUntilTime) == 0x414, "nav time");

class IEntityListener_879b20 {
public:
    virtual void OnEntitySpawned(CBaseEntity_879b20* pEntity) = 0;
};

class CLogicNavigationBase_879b20 {
public:
    virtual ~CLogicNavigationBase_879b20();
    uint64_t m_aBase[0x228 / 8];
};

class CLogicNavigation_879b20 : public CLogicNavigationBase_879b20, public IEntityListener_879b20 {
public:
    virtual void OnEntitySpawned(CBaseEntity_879b20* pEntity) override;
    bool m_bActive;
    uint32_t m_nFlags;
};

void CLogicNavigation_879b20::OnEntitySpawned(CBaseEntity_879b20* pEntity) {
    if (!pEntity || !m_bActive || !(m_nFlags & 1)) {
        return;
    }
    const char* pszTarget = reinterpret_cast<const char*>(m_aBase[0]);
    CEntityIdentity_879b20* pId = pEntity->m_pIdentity;
    if (pId->m_pName != pszTarget) {
        if (!pId->NameMatches(pszTarget ? pszTarget : "")) {
            return;
        }
    }
    if (pEntity->m_flNavIgnoreUntilTime < 3.402823466e+38f) {
        pEntity->m_flNavIgnoreUntilTime = 3.402823466e+38f;
    }
}
