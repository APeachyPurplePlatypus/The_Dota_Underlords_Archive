// src: guess - resolves entity class handle via g_pEntitySystem and propagates flag bits 0x01/0x10/0x20/0x40 from base classes
// server.dll:0xb336a0 (280 B), twin: client.dll:0xa60a00 (280 B)

#include <stdint.h>

class CEntityClass;

struct CEntityClassInfo {
    uint8_t m_Opaque00[0x18];      // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque class info prefix before m_pEntityClass (+0x18)
    CEntityClass* m_pEntityClass;  // +0x18
};

struct CEntityClassDesc {
    const char* m_pName;           // +0x00
};

struct CEntityClassHandle {
    uint64_t m_Value;
};

class CEntitySystem {
public:
    CEntityClassHandle* LookupClassHandle(CEntityClassHandle* pOut, const char* pName); // src: server.dll:0xb1fe70
};

extern CEntitySystem* g_pEntitySystem; // src: server.dll:0x12538a0

class CEntityClass {
public:
    const CEntityClass* GetBaseClass() const {
        return m_pBaseClassInfo ? m_pBaseClassInfo->m_pEntityClass : nullptr;
    }

    void InheritFlag(uint32_t nFlag) {
        if (m_nFlags & nFlag) return;
        for (const CEntityClass* pCur = GetBaseClass(); pCur; pCur = pCur->GetBaseClass()) {
            if (pCur->m_nFlags & nFlag) {
                m_nFlags |= nFlag;
                break;
            }
        }
    }

    void InitFlags();

    uint8_t m_Opaque00[0x30];           // +0x00..+0x30 // RULE-EXCEPTION: filler-member, opaque CEntityClass prefix before m_pClassDesc (+0x30)
    CEntityClassDesc* m_pClassDesc;     // +0x30
    CEntityClassInfo* m_pBaseClassInfo; // +0x38
    CEntityClassHandle m_hClass;        // +0x40
    uint32_t m_nFlags;                  // +0x48
};

void CEntityClass::InitFlags() {
    CEntityClassHandle hOut;
    m_hClass = *g_pEntitySystem->LookupClassHandle(&hOut, m_pClassDesc->m_pName);
    InheritFlag(0x01);
    InheritFlag(0x10);
    InheritFlag(0x20);
    InheritFlag(0x40);
}
