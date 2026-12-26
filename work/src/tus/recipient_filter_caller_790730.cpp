// src: RTTI (.?AVCRecipientFilter@@, .?AVIRecipientFilter@@ in server.dll);
//      server.dll:0x790730 (249 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class IRecipientFilter {
public:
    virtual ~IRecipientFilter() {}
};

class CRecipientFilter : public IRecipientFilter {
public:
    CRecipientFilter(void* pEntity); // src: server.dll:0x7a8d90
    ~CRecipientFilter() override {}

    uint32_t m_nFlags08; // +0x08
    uint32_t m_nFlags0C; // +0x0c
    CUtlVectorKV3<int32_t, CUtlMemoryFixedGrowableKV3<int32_t, 33>> m_Recipients; // +0x10..+0xb0
    uint32_t m_nTailB0; // +0xb0
    uint32_t m_nTailB4; // +0xb4
};
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

class ITempEnts790730 {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void DispatchEntityEffect21(
        CRecipientFilter* pFilter, float flDelay, void* pEntity, int32_t nArg1, int32_t nArg2, void* pExtra); // slot 21 (+0xa8)
};

extern ITempEnts790730 g_TempEnts790730; // src: server.dll:0x11faf98

void DispatchEntityEffect790730(void* pUnused, void* pEntity, int32_t nArg1, int32_t nArg2, void* pExtra) {
    (void)pUnused;
    CRecipientFilter filter(pEntity);
    ITempEnts790730* pTempEnts = &g_TempEnts790730;
    pTempEnts->DispatchEntityEffect21(&filter, 0.0f, pEntity, nArg1, nArg2, pExtra);
}
