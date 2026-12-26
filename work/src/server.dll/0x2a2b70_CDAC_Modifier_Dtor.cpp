// src: RTTI CDAC_Modifier::~CDAC_Modifier (server.dll:0x2a2b70, 390 B, 5 chunks)
#include <stddef.h>
#include <stdint.h>
#include "source2/server_dac_particlemgr.h"
#include "source2/tier1/utlvector.h"

struct CDACModifierParticle {
    ParticleIndex_t m_nIndex;    // +0x00
    int32_t m_nPriority;         // +0x04
    uint8_t m_bDestroyImmediately;  // +0x08
    bool m_bStatusEffect;        // +0x09
    bool m_bHeroEffect;          // +0x0a
    bool m_bOverheadEffect;      // +0x0b
};
static_assert(sizeof(CDACModifierParticle) == 0x0c, "CDACModifierParticle size");

// guess: intrusive link node cleared by ~CDAC_Modifier at +0x008 (three pointers nulled in walk)
struct CDACModifierLinkNode {
    CDACModifierLinkNode* m_pNext;   // +0x00
    void* m_pPrev;                   // +0x08
    void* m_pOwner;                  // +0x10
};

struct CDACModifierLinkList {
    CDACModifierLinkNode* m_pHead;   // +0x00

    ~CDACModifierLinkList() {
        CDACModifierLinkNode* pNode = m_pHead;
        while (pNode != nullptr) {
            CDACModifierLinkNode* pNext = pNode->m_pNext;
            pNode->m_pNext = nullptr;
            pNode->m_pPrev = nullptr;
            pNode->m_pOwner = nullptr;
            pNode = pNext;
        }
        m_pHead = nullptr;
    }
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier();

    CDACModifierLinkList m_LinkList;                   // +0x008
    uint8_t m_Fields010[0x88];                         // +0x010..+0x098
    CUtlVector<CDACModifierParticle> m_iParticles;     // +0x098
    CUtlVector<int32_t> m_vecPendingParticles;         // +0x0b0
};

static_assert(offsetof(CDAC_Modifier, m_iParticles) == 0x098, "m_iParticles offset");
static_assert(offsetof(CDAC_Modifier, m_vecPendingParticles) == 0x0b0, "m_vecPendingParticles offset");

CDAC_Modifier::~CDAC_Modifier() {
    for (int i = 0; i < m_iParticles.Count(); ++i) {
        g_pDACParticleManager->DestroyParticle(
            m_iParticles[i].m_nIndex,
            m_iParticles[i].m_bDestroyImmediately
        );
    }
    m_iParticles.RemoveAll();
}