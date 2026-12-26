// src: RTTI (.?AVCAttributeManager@@ in server.dll & client.dll);
//      server.dll:0x9dac30 (297 B x2 = 594 B) - CAttributeManager::~CAttributeManager().

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class CAttributeManager {
public:
    CAttributeManager() {}
    virtual ~CAttributeManager() {}

    CUtlVectorKV3<uint64_t> m_Vec08; // +0x08..+0x20
    CUtlVectorKV3<uint64_t> m_Vec20; // +0x20..+0x38
    uint64_t m_aFields38[2];         // +0x38..+0x48
    CUtlVectorKV3<uint64_t> m_Vec48; // +0x48..+0x60
};
static_assert(offsetof(CAttributeManager, m_Vec08) == 0x08, "m_Vec08");
static_assert(offsetof(CAttributeManager, m_Vec20) == 0x20, "m_Vec20");
static_assert(offsetof(CAttributeManager, m_Vec48) == 0x48, "m_Vec48");

CAttributeManager* MakeAttributeManager() {
    return new CAttributeManager();
}
