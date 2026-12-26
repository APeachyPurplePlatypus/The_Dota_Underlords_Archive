// src: RTTI (.?AVCRecipientFilter@@, .?AVIRecipientFilter@@ in server.dll);
//      server.dll:0x98b6f0 (237 B).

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

class ITempEnts98B6F0 {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void DispatchEntityEffect(CRecipientFilter* pFilter, float flDelay, void* pEntity, float flScale); // slot 20 (+0xa0)
};

extern ITempEnts98B6F0 g_TempEnts98B6F0; // src: server.dll:0x11faf98

void DispatchScaledEntityEffect98B6F0(void* pEntity, float flValue) {
    CRecipientFilter filter(pEntity);
    ITempEnts98B6F0* pTempEnts = &g_TempEnts98B6F0;
    pTempEnts->DispatchEntityEffect(&filter, 0.0f, pEntity, flValue * 0.1f);
}
