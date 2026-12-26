// src: schema (work/schemas/server.dll.json: CNetworkedIKProceduralTargetContext sizeof 0x40);
//      RTTI (.?AVCNetworkedIKProceduralTargetContext@@);
//      server.dll:0x44b960 (537 B) CNetworkedIKProceduralTargetContext::operator=
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/mathlib_types.h"
#include "source2/networkvar.h"

extern bool operator!=(const Quaternion& a, const Quaternion& b); // src: server.dll:0x44b920

struct CNetworkChainEntity {
    CBaseEntity* m_pEntity;

    CNetworkChainEntity& operator=(const CNetworkChainEntity& other) {
        if (other.m_pEntity != m_pEntity)
            m_pEntity = other.m_pEntity;
        return *this;
    }
    CBaseEntity* Get() const { return m_pEntity; }
};

class CNetworkedIKProceduralTargetContext {
public:
    using ThisClass = CNetworkedIKProceduralTargetContext;

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    CNetworkedIKProceduralTargetContext& operator=(const CNetworkedIKProceduralTargetContext& other);

    void NetworkStateChanged(uint32_t offset, int index, ChangeAccessorFieldPathIndex_t) {
        if (m_pChainEntity.Get() && !(m_pChainEntity.Get()->m_pEntity->m_flags & 0x400)) {
            ChangeAccessorFieldPathIndex_t path = m_PathIndex;
            if (static_cast<int16_t>(path.m_Value) != -1)
                m_pChainEntity.Get()->NetworkStateChanged(offset, index, path);
        }
    }

    CNetworkChainEntity m_pChainEntity;                // +0x08
    ChangeAccessorFieldPathIndex_t m_PathIndex;        // +0x10
    CNetworkVar(int32_t, m_nChainIndex);               // +0x14
    CNetworkVar(int32_t, m_nRuleIndex);                // +0x18
    CNetworkVar(Vector, m_vTargetPosition);            // +0x1c
    CNetworkVar(Quaternion, m_qTargetOrientation);     // +0x28
    CNetworkVar(float, m_flWeight);                    // +0x38
    CNetworkVar(bool, m_bIsValid);                     // +0x3c
};
static_assert(offsetof(CNetworkedIKProceduralTargetContext, m_nChainIndex) == 0x14, "m_nChainIndex");
static_assert(offsetof(CNetworkedIKProceduralTargetContext, m_qTargetOrientation) == 0x28, "m_qTargetOrientation");
static_assert(offsetof(CNetworkedIKProceduralTargetContext, m_flWeight) == 0x38, "m_flWeight");
static_assert(offsetof(CNetworkedIKProceduralTargetContext, m_bIsValid) == 0x3c, "m_bIsValid");
static_assert(sizeof(CNetworkedIKProceduralTargetContext) == 0x40, "CNetworkedIKProceduralTargetContext size");

CNetworkedIKProceduralTargetContext& CNetworkedIKProceduralTargetContext::operator=(
    const CNetworkedIKProceduralTargetContext& other) {
    m_pChainEntity = other.m_pChainEntity;
    m_PathIndex = other.m_PathIndex;
    m_nChainIndex = other.m_nChainIndex;
    m_nRuleIndex = other.m_nRuleIndex;
    m_vTargetPosition = other.m_vTargetPosition;
    m_qTargetOrientation = other.m_qTargetOrientation;
    m_flWeight = other.m_flWeight;
    m_bIsValid = other.m_bIsValid;
    return *this;
}
