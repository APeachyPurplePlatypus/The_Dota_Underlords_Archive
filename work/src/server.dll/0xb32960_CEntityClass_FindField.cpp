// src: guess - walks CEntityClass base chain and binary-searches sorted field map by symbol handle
// server.dll:0xb32960 (180 B), twin: client.dll:0xa60270 (180 B)

#include <stdint.h>

class CEntityClass;

struct CEntityClassInfo {
    uint8_t m_Opaque00[0x18];      // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque class info prefix before m_pEntityClass (+0x18)
    CEntityClass* m_pEntityClass;  // +0x18
};

struct CEntityClassHandle {
    int64_t m_Value;
};

struct CFieldDesc {
    uint8_t m_Opaque00[0x0c];      // +0x00..+0x0c // RULE-EXCEPTION: filler-member, opaque field desc prefix before m_nOffset (+0x0c)
    uint32_t m_nOffset;            // +0x0c
};

struct CFieldMapEntry {
    int64_t m_Key;                 // +0x00
    CFieldDesc* m_pDesc;           // +0x08
};

struct CFieldMap {
    int32_t m_Size;                // +0x00
    int32_t m_Reserved;            // +0x04
    CFieldMapEntry* m_pElements;   // +0x08

    int32_t Find(int64_t nKey) const {
        int32_t nLow = 0;
        int32_t nHigh = m_Size - 1;
        while (nLow <= nHigh) {
            int32_t nMid = (nLow + nHigh) >> 1;
            int64_t nMidKey = m_pElements[nMid].m_Key;
            if (nMidKey < nKey) {
                nLow = nMid + 1;
            } else if (nMidKey > nKey) {
                nHigh = nMid - 1;
            } else {
                return nMid;
            }
        }
        return -1;
    }
};

class CEntitySystem {
public:
    CEntityClassHandle* LookupClassHandle(CEntityClassHandle* pOut, const char* pName); // src: server.dll:0xb1fe70
};

extern CEntitySystem* g_pEntitySystem; // src: server.dll:0x12538a0

class CEntityClass {
public:
    CEntityClass* GetBaseClass() const {
        return m_pBaseClassInfo ? m_pBaseClassInfo->m_pEntityClass : nullptr;
    }

    uint8_t* FindField(const char* pName, uint8_t* pBase);

    uint8_t m_Opaque00[0x38];           // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque CEntityClass prefix before m_pBaseClassInfo (+0x38)
    CEntityClassInfo* m_pBaseClassInfo; // +0x38
    uint8_t m_Opaque40[0x98];           // +0x40..+0xd8 // RULE-EXCEPTION: filler-member, opaque CEntityClass fields before m_FieldMap (+0xd8)
    CFieldMap m_FieldMap;               // +0xd8
};

uint8_t* CEntityClass::FindField(const char* pName, uint8_t* pBase) {
    CEntityClass* pCur = this;
    do {
        CEntityClassHandle hOut;
        int64_t nKey = g_pEntitySystem->LookupClassHandle(&hOut, pName)->m_Value;
        int32_t nIdx = pCur->m_FieldMap.Find(nKey);
        if (nIdx >= 0) {
            return pBase + pCur->m_FieldMap.m_pElements[nIdx].m_pDesc->m_nOffset;
        }
        pCur = pCur->GetBaseClass();
    } while (pCur);
    return nullptr;
}
