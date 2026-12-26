// src: RTTI (.?AVCAnimationLayer@@); schema (CAnimationLayer sizeof 0xb0, CUtlVectorEmbeddedNetworkVar sizeof 0x48);
//      server.dll:0x437130 (488 B, 5 chunks) CUtlVectorEmbeddedNetworkVar<CAnimationLayer>::operator=
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_entities.h"
#include "source2/mathlib_types.h"
#include "source2/networkvar.h"
#include "source2/tier1_containers.h"

// Reuse CFieldPath and CNetworkedSequenceOperation from predictioncopy.h while defining the server CAnimationLayer.
#define CAnimationLayer CClientAnimationLayer
#include "source2/predictioncopy.h"
#undef CAnimationLayer

struct CNetworkChainEntity {
    CBaseEntity* m_pEntity;

    CNetworkChainEntity& operator=(const CNetworkChainEntity& other) {
        if (other.m_pEntity != m_pEntity)
            m_pEntity = other.m_pEntity;
        return *this;
    }
};

// src: schema (work/schemas/server.dll.json CAnimationLayer, sizeof 0xb0)
class CAnimationLayer {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    ~CAnimationLayer() {}

    void CopyFrom(const CAnimationLayer& other); // src: server.dll:0x6ed720

    CAnimationLayer& operator=(const CAnimationLayer& other) {
        if (this != &other) {
            CopyFrom(other);
        }
        return *this;
    }

    CNetworkChainEntity m_pChainEntity;                // +0x08
    ChangeAccessorFieldPathIndex_t m_PathIndex;        // +0x10
    CNetworkedSequenceOperation m_op;                  // +0x18
    int32_t m_nOrder;                                  // +0x58
    CNetworkedQuantizedFloat m_flPlaybackRate;         // +0x60
    uint32_t m_bLooping;                               // +0x78
    int32_t m_nNewSequenceParity;                      // +0x7c
    int32_t m_nFlags;                                  // +0x80
    uint32_t m_bSequenceFinished;                      // +0x84
    float m_flKillRate;                                // +0x88
    float m_flKillDelay;                               // +0x8c
    float m_flLayerAnimtime;                           // +0x90
    float m_flLayerFadeOuttime;                        // +0x94
    int32_t m_nActivity;                               // +0x98
    int32_t m_nPriority;                               // +0x9c
    float m_flLastEventCycle;                          // +0xa0
    float m_flLastAccess;                              // +0xa4
    void* m_pOverlayController;                        // +0xa8
};
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer size");

template <> int CUtlVector<CAnimationLayer>::InsertMultipleBefore(int elem, int num); // src: server.dll:0x3e4d40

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
                int nRemove = -nDelta;
                for (int i = this->m_Size - nRemove; i < this->m_Size; ++i) {
                    this->m_Memory.Base()[i].~T();
                }
                this->m_Size -= nRemove;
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
static_assert(sizeof(CServerUtlVectorEmbeddedNetworkVar<CAnimationLayer>) == 0x48, "size 0x48");

template CServerUtlVectorEmbeddedNetworkVar<CAnimationLayer>&
CServerUtlVectorEmbeddedNetworkVar<CAnimationLayer>::operator=(
    const CServerUtlVectorEmbeddedNetworkVar<CAnimationLayer>&);
