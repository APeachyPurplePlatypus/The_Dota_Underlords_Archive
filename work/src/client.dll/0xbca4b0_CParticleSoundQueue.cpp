// src: str "CTSListBase: Misaligned list\n", "CTSQueue: Misaligned queue\n",
//      "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier0\\tslist.h" (client.dll:0xbca4b0, 369 B);
//      str "position", "control_point" (client.dll:0xbca830, 853 B, 3 chunks);
//      neighbor client.dll:0xbca6c0 (353 B, 3 chunks); global g_pSoundOpSystem (client.dll:0x111bd40).
// Reconstructed Source 2 client particleslib CParticleSoundQueue constructor, Shutdown, and Update.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "include/tslist_queue.h"
#include "source2/interfaces/isoundopsystem.h"
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

struct SoundEventGuid_t {
    uint32_t m_nGuid;
    SoundEventGuid_t() : m_nGuid(0) {}
    SoundEventGuid_t(uint32_t nGuid) : m_nGuid(nGuid) {}
    operator uint32_t() const { return m_nGuid; }
};
static_assert(sizeof(SoundEventGuid_t) == 4, "SoundEventGuid_t size");

// Typed sound event field value (client particleslib form using global operator new/delete).
// src: client.dll:0xbca830 (calls operator new 0x8d90d0 and operator delete 0x286480; TYPE_VECTOR = 10).
struct SoundEventFieldValue_t { // guess: names
    enum { TYPE_VECTOR = 10 };

    explicit SoundEventFieldValue_t(const Vector& vecValue) {
        m_pHeapData = nullptr;
        Vector vecCopy;
        vecCopy.z = vecValue.z;
        vecCopy.y = vecValue.y;
        vecCopy.x = vecValue.x;
        m_nElementSize = sizeof(Vector);
        m_nType = TYPE_VECTOR;
        m_pHeapData = ::operator new(sizeof(Vector));
        m_nSize = sizeof(Vector);
        *static_cast<Vector*>(m_pHeapData) = vecCopy;
    }

    ~SoundEventFieldValue_t() {
        if (m_nSize > sizeof(m_InlineData)) {
            ::operator delete(m_pHeapData);
        }
    }

    uint8_t m_nType;         // +0x00
    uint32_t m_nElementSize; // +0x04
    uint32_t m_nSize;        // +0x08
    union {                  // +0x10
        void* m_pHeapData;
        uint8_t m_InlineData[8];
    };
};
static_assert(sizeof(SoundEventFieldValue_t) == 0x18, "SoundEventFieldValue_t size");

// Queued particle sound entry (client.dll:0xbca6c0, 0xbca830, 0xbcabc0).
struct ParticleSoundQueueEntry_t { // guess: names
    const char* m_pszSoundName;  // +0x00
    Vector m_vPosition;          // +0x08..+0x14
    Vector m_vControlPoint;      // +0x14..+0x20
    float m_flVolume;            // +0x20
    float m_flPitch;             // +0x24
    int32_t m_nSoundFlags;       // +0x28
    float m_flStartTime;         // +0x2c
    int32_t m_nEntityIndex;      // +0x30
    bool m_bUpdated;             // +0x34
    uint8_t m_nStopState;        // +0x35
    bool m_bKeepPlaying;         // +0x36
    bool m_bHasControlPoint;     // +0x37
    SoundEventGuid_t m_nGuid;    // +0x38
    int32_t m_nSortOrder;        // +0x3c
};
static_assert(sizeof(ParticleSoundQueueEntry_t) == 0x40, "ParticleSoundQueueEntry_t size");

class CParticleSoundQueue { // guess: name
public:
    CParticleSoundQueue(bool bEnabled); // src: client.dll:0xbca4b0 (369 B)
    void Shutdown();                    // src: client.dll:0xbca6c0 (353 B, 3 chunks)
    void Update();                      // src: client.dll:0xbca830 (853 B, 3 chunks)

    bool m_bEnabled;                                             // +0x00
    alignas(16) CTSQueue<ParticleSoundQueueEntry_t*, 0> m_Queue; // +0x10..+0x50
    CUtlVector<ParticleSoundQueueEntry_t*> m_PendingSounds;      // +0x50..+0x68
};
static_assert(offsetof(CParticleSoundQueue, m_Queue) == 0x10, "CParticleSoundQueue::m_Queue");
static_assert(offsetof(CParticleSoundQueue, m_PendingSounds) == 0x50, "CParticleSoundQueue::m_PendingSounds");

// client.dll:0xbca4b0 (369 B)
CParticleSoundQueue::CParticleSoundQueue(bool bEnabled) : m_bEnabled(false) {
    m_bEnabled = bEnabled;
}

// client.dll:0xbca6c0 (353 B, 3 chunks)
void CParticleSoundQueue::Shutdown() {
    ParticleSoundQueueEntry_t* pEntry;
    while (m_Queue.PopItem(&pEntry)) {
        m_PendingSounds.AddToTail(pEntry);
    }
    while (m_PendingSounds.Count() > 0) {
        ParticleSoundQueueEntry_t* pItem = m_PendingSounds[0];
        if (pItem->m_nGuid.m_nGuid != 0) {
            g_pSoundOpSystem->StopSoundGuid(pItem->m_nGuid);
            pItem->m_nGuid.m_nGuid = 0;
        }
        m_PendingSounds.Remove(0);
    }
}

// client.dll:0xbca830 (853 B, 3 chunks)
void CParticleSoundQueue::Update() {
    ParticleSoundQueueEntry_t* pEntry;
    while (m_Queue.PopItem(&pEntry)) {
        m_PendingSounds.AddToTail(pEntry);
    }
    for (int i = 0; i < m_PendingSounds.Count(); ++i) {
        if (m_PendingSounds[i]->m_nStopState == 1) {
            ParticleSoundQueueEntry_t* pItem = m_PendingSounds[i];
            m_PendingSounds.ShiftElementsLeft(i, 1);
            --m_PendingSounds.m_Size;
            --i;
            if (!pItem->m_bKeepPlaying) {
                g_pSoundOpSystem->StopSoundGuid(pItem->m_nGuid);
            }
            pItem->m_nGuid.m_nGuid = 0;
            delete pItem;
            continue;
        }
        if (m_PendingSounds[i]->m_nGuid.m_nGuid == 0) {
            uint32_t nGuid;
            m_PendingSounds[i]->m_nGuid.m_nGuid = *g_pSoundOpSystem->StartSoundEvent(
                &nGuid, m_PendingSounds[i]->m_pszSoundName, CEntityIndex(0), m_bEnabled, -1, nullptr, 0);
        }
        {
            SoundEventFieldValue_t posVal(m_PendingSounds[i]->m_vPosition);
            g_pSoundOpSystem->SetSoundEventPublicParam(m_PendingSounds[i]->m_nGuid, "position", &posVal, 0);
        }
        if (m_PendingSounds[i]->m_bHasControlPoint) {
            SoundEventFieldValue_t cpVal(m_PendingSounds[i]->m_vControlPoint);
            g_pSoundOpSystem->SetSoundEventPublicParam(m_PendingSounds[i]->m_nGuid, "control_point", &cpVal, 0);
        }
    }
}
