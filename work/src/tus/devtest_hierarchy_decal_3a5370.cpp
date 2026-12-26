// src: RTTI (.?AVCDevtestHierarchy@@, .?AVCRecipientFilter@@, .?AVIRecipientFilter@@ in server.dll);
//      server.dll:0x3a5370 (276 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class IDecalLookup3A5370 {
public:
    virtual int32_t GetDecalIndex(const char* pszName); // slot 0 (+0x00)
};

class IRecipientFilter {
public:
    virtual ~IRecipientFilter() {}
};

class CRecipientFilter : public IRecipientFilter {
public:
    CRecipientFilter(); // src: server.dll:0x3c7050
    ~CRecipientFilter() override {}

    uint32_t m_nFlags08; // +0x08
    uint32_t m_nFlags0C; // +0x0c
    CUtlVectorKV3<int32_t, CUtlMemoryFixedGrowableKV3<int32_t, 33>> m_Recipients; // +0x10..+0xb0
    uint32_t m_nTailB0; // +0xb0
    uint32_t m_nTailB4; // +0xb4
};
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

struct CEntityParent3A5370 {
    uint32_t m_aWords[21]; // +0x00..+0x54
    uint16_t m_nIndex;     // +0x54
};
static_assert(offsetof(CEntityParent3A5370, m_nIndex) == 0x54, "m_nIndex offset");

struct CEntityDecal3A5370 {
    float m_aPos[3];                // +0x00..+0x0c
    float m_vecDecalPos[3];         // +0x0c..+0x18
    uint32_t m_aFields18[18];       // +0x18..+0x60
    CEntityParent3A5370* m_pParent; // +0x60
    uint32_t m_aFields68[10];       // +0x68..+0x90
    int32_t m_nField90;             // +0x90
};
static_assert(offsetof(CEntityDecal3A5370, m_vecDecalPos) == 0x0c, "m_vecDecalPos offset");
static_assert(offsetof(CEntityDecal3A5370, m_pParent) == 0x60, "m_pParent offset");
static_assert(offsetof(CEntityDecal3A5370, m_nField90) == 0x90, "m_nField90 offset");

class ITempEnts3A5370 {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void ApplyEntityDecal(
        CRecipientFilter* pFilter, float flDelay, const float* pPos,
        CEntityDecal3A5370* pEntity, int32_t nField90, uint32_t nParentIdx, int32_t nDecalIndex); // slot 12 (+0x60)
};

extern IDecalLookup3A5370* g_pDecalLookup3A5370; // src: server.dll:0x1195170
extern ITempEnts3A5370 g_TempEnts3A5370;         // src: server.dll:0x11faf98

class CDevtestHierarchy {
public:
    void ApplyDecalToEntity(CEntityDecal3A5370* pEntity, const char* pszDecalName);
};

void CDevtestHierarchy::ApplyDecalToEntity(CEntityDecal3A5370* pEntity, const char* pszDecalName) {
    int32_t nDecal = g_pDecalLookup3A5370->GetDecalIndex(pszDecalName);
    if (nDecal >= 0) {
        CRecipientFilter filter;
        uint32_t nParentIdx = pEntity->m_pParent ? pEntity->m_pParent->m_nIndex : 0;
        ITempEnts3A5370* pTempEnts = &g_TempEnts3A5370;
        pTempEnts->ApplyEntityDecal(
            &filter, 0.0f, pEntity->m_vecDecalPos, pEntity, pEntity->m_nField90, nParentIdx, nDecal);
    }
}
