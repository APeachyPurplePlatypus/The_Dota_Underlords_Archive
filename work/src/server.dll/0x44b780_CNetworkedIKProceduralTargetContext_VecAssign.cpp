// src: schema (work/schemas/server.dll.json: CNetworkedIKContext::m_ProceduralTargetContexts +0x08 span 0x48,
//      CNetworkedIKProceduralTargetContext sizeof 0x40);
//      RTTI (.?AVCNetworkedIKProceduralTargetContext@@);
//      server.dll:0x44b780 (416 B, 5 chunks) CUtlVectorEmbeddedNetworkVar<CNetworkedIKProceduralTargetContext>::operator=
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_entities.h"
#include "source2/mathlib_types.h"
#include "source2/networkvar.h"
#include "source2/tier1_containers.h"
#include "source2/predictioncopy.h"

struct CNetworkChainEntity {
    CBaseEntity* m_pEntity;

    CNetworkChainEntity& operator=(const CNetworkChainEntity& other) {
        if (other.m_pEntity != m_pEntity)
            m_pEntity = other.m_pEntity;
        return *this;
    }
};

class CNetworkedIKProceduralTargetContext {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    CNetworkedIKProceduralTargetContext& operator=(const CNetworkedIKProceduralTargetContext& other); // src: server.dll:0x44b960

    CNetworkChainEntity m_pChainEntity;                // +0x08
    ChangeAccessorFieldPathIndex_t m_PathIndex;        // +0x10
    int32_t m_nChainIndex;                             // +0x14
    int32_t m_nRuleIndex;                              // +0x18
    Vector m_vTargetPosition;                          // +0x1c
    Quaternion m_qTargetOrientation;                   // +0x28
    float m_flWeight;                                  // +0x38
    bool m_bIsValid;                                   // +0x3c
};
static_assert(sizeof(CNetworkedIKProceduralTargetContext) == 0x40, "CNetworkedIKProceduralTargetContext size");

template <> int CUtlVector<CNetworkedIKProceduralTargetContext>::InsertMultipleBefore(int elem, int num); // src: server.dll:0x44b620

class CNetworkedIKContext;

// src: schema CNetworkedIKContext::m_ProceduralTargetContexts (sizeof 0x48 on server)
template <typename T>
class CServerUtlVectorEmbeddedNetworkVar : public CUtlVector<T> {
public:
    CServerUtlVectorEmbeddedNetworkVar& operator=(const CServerUtlVectorEmbeddedNetworkVar& other) {
        if (&other != this) {
            int nNewSize = other.m_Size;
            int nDelta = nNewSize - this->m_Size;
            if (nDelta > 0) {
                this->InsertMultipleBefore(this->m_Size, nDelta);
            } else if (nDelta < 0) {
                this->m_Size = nNewSize;
            }
            for (int i = 0; i < nNewSize; ++i) {
                this->m_Memory.Base()[i] = other.m_Memory.Base()[i];
            }
        }
        m_pChainEntity = other.m_pChainEntity;
        m_pChangeAccessor = other.m_pChangeAccessor;
        m_FieldPath = other.m_FieldPath;
        m_bPathValid = other.m_bPathValid;
        m_bChangeAccessorDirty = other.m_bChangeAccessorDirty;
        return *this;
    }

    CNetworkChainEntity m_pChainEntity; // +0x18
    void* m_pChangeAccessor;            // +0x20
    CFieldPath m_FieldPath;             // +0x28
    bool m_bPathValid;                  // +0x40
    bool m_bChangeAccessorDirty;        // +0x41
};
static_assert(sizeof(CServerUtlVectorEmbeddedNetworkVar<CNetworkedIKProceduralTargetContext>) == 0x48, "size 0x48");

template CServerUtlVectorEmbeddedNetworkVar<CNetworkedIKProceduralTargetContext>&
CServerUtlVectorEmbeddedNetworkVar<CNetworkedIKProceduralTargetContext>::operator=(
    const CServerUtlVectorEmbeddedNetworkVar<CNetworkedIKProceduralTargetContext>&);
