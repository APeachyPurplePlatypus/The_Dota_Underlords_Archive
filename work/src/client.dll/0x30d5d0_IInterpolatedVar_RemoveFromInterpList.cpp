// src: guess - IInterpolatedVar::RemoveFromInterpList (client.dll:0x30d5d0, 322 B);
//      called by CWrappedInterpolatedVarGuts dtor / UpdateInterpolation (0x306acd, 0x7d31b0, 0x7e3f40);
//      removes this from g_ActiveInterpVars[nHistory][GetSplitSlot()] (client.dll:0x1190cc0, 2x2 CUtlHash).

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/generichash.h"
#include "source2/tier1/utlhash.h"

struct InterpListCallback {
    void* m_pContext;
    void* m_pFunc;

    InterpListCallback() {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setzero_si128());
    }
};
static_assert(sizeof(InterpListCallback) == 16, "InterpListCallback size");

class IInterpolatedVar;

struct InterpListEntry_t {
    void* m_pOwner;                  // +0x00
    InterpListCallback m_Callback;   // +0x08
    IInterpolatedVar* m_pVar;        // +0x18
};
static_assert(sizeof(InterpListEntry_t) == 0x20, "InterpListEntry_t size");

struct InterpListEntryCompare {
    bool operator()(const InterpListEntry_t& lhs, const InterpListEntry_t& rhs) const {
        return lhs.m_pVar == rhs.m_pVar;
    }
};

struct InterpListEntryHash {
    unsigned int operator()(const InterpListEntry_t& entry) const {
        return MurmurHash2(&entry.m_pVar, sizeof(entry.m_pVar), 0x3501a674u);
    }
};

class CInterpListHash : public CUtlHash<InterpListEntry_t, InterpListEntryCompare, InterpListEntryHash> {
public:
    void Remove(UtlHashHandle_t handle) {
        int ndxBucket = GetBucketIndex(handle);
        int ndxKeyData = GetKeyDataIndex(handle);
        if (m_Buckets[ndxBucket].IsValidIndex(ndxKeyData)) {
            m_Buckets[ndxBucket].FastRemove(ndxKeyData);
        }
    }
};
static_assert(sizeof(CInterpListHash) == 0x20, "CInterpListHash size");

extern CInterpListHash g_ActiveInterpVars[2][2]; // src: client.dll:0x1190cc0

class IInterpolatedVar {
public:
    virtual ~IInterpolatedVar() {} // slot 0 (+0x00)
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11();
    virtual void SetInActiveList(int nHistory, bool bInList); // slot 12 (+0x60)
    virtual bool IsInActiveList(int nHistory);                // slot 13 (+0x68)
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44();
    virtual int GetInterpListSlot(); // slot 45 (+0x168)

    void RemoveFromInterpList(int nHistory); // src: client.dll:0x30d5d0
};

void IInterpolatedVar::RemoveFromInterpList(int nHistory) {
    int nSlot = GetInterpListSlot();
    CInterpListHash& hash = g_ActiveInterpVars[nHistory][nSlot];
    InterpListEntry_t key;
    key.m_pVar = this;
    if (IsInActiveList(nHistory)) {
        SetInActiveList(nHistory, false);
        UtlHashHandle_t h = hash.Find(key);
        hash.Remove(h);
    }
}
