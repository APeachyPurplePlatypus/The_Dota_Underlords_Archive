// src: schema (C_DAC_Underlord in work/schemas/client.dll.json: sizeof 2776, m_sQueuedScene@0xa70, m_pAmbientEffect@0xa78, m_pCosmeticParticleEffect@0xa98)
// client.dll:0x62f470 (328 B, build 552) - C_DAC_Underlord::~C_DAC_Underlord

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"

struct CDacWpParticleList;

struct CDacWpParticleLink {
    CDacWpParticleLink* m_pNext;  // +0x00
    CDacWpParticleLink* m_pPrev;  // +0x08
    CDacWpParticleList* m_pOwner; // +0x10
    void* m_pExtra;               // +0x18

    ~CDacWpParticleLink();
};
static_assert(sizeof(CDacWpParticleLink) == 0x20, "CDacWpParticleLink");

struct CDacWpParticleList {
    void* m_pReserved00;         // +0x00
    CDacWpParticleLink* m_pHead; // +0x08
};

inline CDacWpParticleLink::~CDacWpParticleLink() {
    CDacWpParticleList* pOwner = m_pOwner;
    if (pOwner) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (pOwner->m_pHead == this) {
            CDacWpParticleLink* pNext = m_pNext;
            pOwner->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pOwner = nullptr;
    }
}

struct CBaseFlexDtorBase {
    ~CBaseFlexDtorBase(); // src: client.dll:0x7d31b0
    uint8_t m_BaseBytes[0xa70];
};
static_assert(sizeof(CBaseFlexDtorBase) == 0xa70, "CBaseFlexDtorBase");

struct QueuedSceneString {
    char* m_pData;
    void Purge(); // src: client.dll:0xaf4d00
    ~QueuedSceneString() {
        if (m_pData) {
            Purge();
        }
    }
};
static_assert(sizeof(QueuedSceneString) == 0x08, "QueuedSceneString");

class C_DAC_Underlord : public CBaseFlexDtorBase {
public:
    QueuedSceneString m_sQueuedScene;               // +0xa70 (2672)
    CDacWpParticleLink m_pAmbientEffect;            // +0xa78 (2680)
    CDacWpParticleLink m_pCosmeticParticleEffect;   // +0xa98 (2712)
    CUtlVector<void*> m_Attachments;                // +0xab8 (2744)
    bool m_bOutfitUpdateQueued;                     // +0xad0 (2768)
    uint8_t m_ReservedAD1[7];                       // +0xad1

    ~C_DAC_Underlord();
};
static_assert(offsetof(C_DAC_Underlord, m_sQueuedScene) == 2672, "m_sQueuedScene");
static_assert(offsetof(C_DAC_Underlord, m_pAmbientEffect) == 2680, "m_pAmbientEffect");
static_assert(offsetof(C_DAC_Underlord, m_pCosmeticParticleEffect) == 2712, "m_pCosmeticParticleEffect");
static_assert(offsetof(C_DAC_Underlord, m_Attachments) == 2744, "m_Attachments");
static_assert(offsetof(C_DAC_Underlord, m_bOutfitUpdateQueued) == 2768, "m_bOutfitUpdateQueued");
static_assert(sizeof(C_DAC_Underlord) == 2776, "C_DAC_Underlord");

C_DAC_Underlord::~C_DAC_Underlord() {
}
