// src: guess - particle-link owner destructor with string vector and base dtor
// client.dll:0x61f030 (389 B, build 552)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"

struct CDacParticleLinkList;

struct CDacParticleLink {
    CDacParticleLink* m_pNext;      // +0x00
    CDacParticleLink* m_pPrev;      // +0x08
    CDacParticleLinkList* m_pOwner; // +0x10
    void* m_pExtra;                 // +0x18

    ~CDacParticleLink();
};
static_assert(sizeof(CDacParticleLink) == 0x20, "CDacParticleLink");

struct CDacParticleLinkList {
    void* m_pContext;            // +0x00
    CDacParticleLink* m_pHead;   // +0x08
};

inline CDacParticleLink::~CDacParticleLink() {
    CDacParticleLinkList* pOwner = m_pOwner;
    if (pOwner) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (pOwner->m_pHead == this) {
            CDacParticleLink* pNext = m_pNext;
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

struct CBaseParticleOwner {
    ~CBaseParticleOwner(); // src: client.dll:0x6e3b30
    uint8_t m_BaseBytes[0xb20];
};
static_assert(sizeof(CBaseParticleOwner) == 0xb20, "CBaseParticleOwner");

struct CReleaseableString {
    char* m_pData;
    void Purge(); // src: client.dll:0xaf4d00
    ~CReleaseableString() {
        if (m_pData) {
            Purge();
        }
    }
};
static_assert(sizeof(CReleaseableString) == 0x08, "CReleaseableString");

class CParticleLinkOwner : public CBaseParticleOwner {
public:
    CUtlVector<CReleaseableString> m_Strings; // +0xb20
    CReleaseableString m_PrimaryString;       // +0xb38
    CDacParticleLink m_PrimaryLink;           // +0xb40
    CDacParticleLink m_SecondaryLink;         // +0xb60

    ~CParticleLinkOwner();
};
static_assert(offsetof(CParticleLinkOwner, m_Strings) == 0xb20, "m_Strings");
static_assert(offsetof(CParticleLinkOwner, m_PrimaryString) == 0xb38, "m_PrimaryString");
static_assert(offsetof(CParticleLinkOwner, m_PrimaryLink) == 0xb40, "m_PrimaryLink");
static_assert(offsetof(CParticleLinkOwner, m_SecondaryLink) == 0xb60, "m_SecondaryLink");
static_assert(sizeof(CParticleLinkOwner) == 0xb80, "CParticleLinkOwner");

CParticleLinkOwner::~CParticleLinkOwner() {
}
