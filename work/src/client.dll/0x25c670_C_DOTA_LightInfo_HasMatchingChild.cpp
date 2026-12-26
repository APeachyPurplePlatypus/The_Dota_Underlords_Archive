// src: RTTI C_DOTA_LightInfo (client.dll:0x25c670)
// Checks whether any child entity of the attached scene/model node matches one of 3 class tokens.
#include <stdint.h>

struct CEntClassDesc_t {
    uint64_t m_Reserved00;
    uint64_t m_Reserved08;
    int32_t m_nClassToken; // +0x10
};

struct CEntClassTable_t {
    uint8_t m_aFields[0x28];
    CEntClassDesc_t* m_pEntries; // +0x28 (stride 0x18)
};

struct CEntClassInfo_t {
    uint64_t m_Reserved00;
    uint64_t m_Reserved08;
    int32_t m_nClassIndex; // +0x10
};

struct CEntTypeDb {
    CEntClassInfo_t* LookupById(int32_t nId, int32_t nFlags) {
        typedef CEntClassInfo_t* (*Fn)(CEntTypeDb*, int32_t, int32_t);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vt[0x08 / 8])(this, nId, nFlags);
    }
};

struct CEntSystem {
    CEntTypeDb* GetTypeDb() {
        typedef CEntTypeDb* (*Fn)(CEntSystem*);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vt[0x88 / 8])(this);
    }
};

struct ILightChild {
    void GetClassId(int32_t* pOutId) {
        typedef void (*Fn)(ILightChild*, int32_t*);
        void** vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<Fn>(vt[0x3f0 / 8])(this, pOutId);
    }
};

struct ILightChildList {
    int GetCount() {
        typedef int (*Fn)(ILightChildList*);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vt[0x60 / 8])(this);
    }

    ILightChild* GetAt(int nIndex) {
        typedef ILightChild* (*Fn)(ILightChildList*, int);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vt[0x70 / 8])(this, nIndex);
    }
};

struct CLightTarget {
    uint8_t m_aFields[0x250];
    ILightChildList* m_pChildren; // +0x250
};

struct CLightOwner {
    CLightTarget* GetTarget() {
        typedef CLightTarget* (*Fn)(CLightOwner*);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vt[0x48 / 8])(this);
    }
};

struct CLightAttachment {
    uint64_t m_Reserved00;
    CLightOwner* m_pOwner; // +0x08
};

extern CEntSystem* g_pEntSystem;
extern CEntClassTable_t* g_pEntClassTable;
extern int32_t g_nLightClassTokenA;
extern int32_t g_nLightClassTokenB;
extern int32_t g_nLightClassTokenC;

class C_DOTA_LightInfo {
public:
    bool HasMatchingChildClass();

    uint8_t m_aFields[0x48];
    CLightAttachment* m_pAttachment; // +0x48
};

bool C_DOTA_LightInfo::HasMatchingChildClass() {
    if (m_pAttachment == nullptr) {
        return false;
    }
    CLightTarget* pTarget = m_pAttachment->m_pOwner->GetTarget();
    if (pTarget == nullptr) {
        return false;
    }
    ILightChildList* pList = pTarget->m_pChildren;
    if (pList == nullptr) {
        return false;
    }
    int nCount = pList->GetCount();
    for (int i = 0; i < nCount; ++i) {
        ILightChild* pChild = pList->GetAt(i);
        int32_t nId;
        pChild->GetClassId(&nId);
        CEntClassInfo_t* pInfo = g_pEntSystem->GetTypeDb()->LookupById(nId, 0);
        int32_t nToken = g_pEntClassTable->m_pEntries[pInfo->m_nClassIndex].m_nClassToken;
        if (g_nLightClassTokenA == nToken || g_nLightClassTokenB == nToken || g_nLightClassTokenC == nToken) {
            return true;
        }
    }
    return false;
}
