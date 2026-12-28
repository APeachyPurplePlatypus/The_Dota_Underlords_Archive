// server.dll:0xbceb60, client.dll:0xbe5030 (546 B); server.dll:0xbce980, client.dll:0xbe4be0, host.dll:0x29b5d0 (470 B x3)
// src: str "SurfacePropertiesList", "surfacePropertyName"; callers server.dll:0x753760 (CGameSurfacePropertiesList::LoadFromFile) and 0x753910; the virtual functions
//      are those of CGameSurfacePropertiesList (slot 2 is ApplySurfaceKV3, server.dll:0x753550).
//      guess: names of the base class, its methods and the table interface
#include "source2/interfaces/istringtokensystem.h"
#include "source2/tier1/kv3_context.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// A KeyValues3 file read into its own context (constructor server.dll:0xbce830)
class CKV3FileContext {
public:
    CUtlString m_strError;        // +0x00
    CKeyValues3Context m_Context; // +0x08
    bool m_bLoaded;               // +0x638
};
static_assert(offsetof(CKV3FileContext, m_bLoaded) == 0x638, "CKV3FileContext::m_bLoaded");

struct SurfacePropertyEntry_t {
    uint8_t m_Description[0x10]; // +0x00 not read here // RULE-EXCEPTION: filler-member, members that this source does not use
    int m_nIndex;                // +0x10 index in the surface property table
    int m_nBaseIndex;            // +0x14 negative if the entry has no base
};

class ISurfacePropertyTable {
public:
    virtual ~ISurfacePropertyTable();
    virtual SurfacePropertyEntry_t* Find(CUtlStringToken name, bool* pFound) = 0;
    virtual int GetCount() const = 0;
    virtual const SurfacePropertyEntry_t* GetEntry(int nIndex) const = 0;
};

// Sets each element to the index of the list entry with the same name, or to -1
// src: server.dll:0xbce980, client.dll:0xbe4be0, host.dll:0x29b5d0 (470 B x3); str "surfacePropertyName" (0xd7d57ffb)
void FindListEntries(CUtlVector<int, CUtlMemoryFixedGrowable<int, 256> >& entries, KeyValues3* pList, ISurfacePropertyTable* pTable) {
    entries.SetCountNonDestructively(pTable->GetCount());
    entries.FillWithValue(-1);
    if (!pList)
        return;
    for (int i = 0; i < pList->GetArrayElementCount(); ++i) {
        KeyValues3* pElem = pList->GetArrayElementChecked(i);
        const char* pszName = pElem->GetMemberStringRaw(CKV3MemberName(0xd7d57ffbu, "surfacePropertyName"), "");
        bool bFound = false;
        SurfacePropertyEntry_t* pEntry = pTable->Find(StringTokenOrZero(pszName), &bFound);
        if (bFound && pEntry)
            entries[pEntry->m_nIndex] = i;
    }
}

class CSurfacePropertiesListBase {
public:
    virtual void SetCount(int nCount) = 0;
    virtual void SetBase(int nIndex, int nBaseIndex) = 0;
    virtual void ApplySurfaceKV3(int nIndex, KeyValues3* pKV) = 0;

    bool Load(CKV3FileContext& file, ISurfacePropertyTable* pTable);
};

bool CSurfacePropertiesListBase::Load(CKV3FileContext& file, ISurfacePropertyTable* pTable) {
    if (file.m_bLoaded) {
        KeyValues3* pList = file.m_Context.Root()->FindMemberStatic(0xd9eb3521, "SurfacePropertiesList");
        if (pTable) {
            int nCount = pTable->GetCount();
            SetCount(nCount);
            CUtlVectorFixedGrowable<int, 256> entries;
            FindListEntries(entries, pList, pTable);
            for (int i = 0; i < nCount; ++i) {
                const SurfacePropertyEntry_t* pEntry = pTable->GetEntry(i);
                if (pEntry->m_nBaseIndex >= 0)
                    SetBase(i, pEntry->m_nBaseIndex);
                int nListIndex = entries[i];
                if (nListIndex >= 0) {
                    KeyValues3* pSurface = pList->GetArrayElementChecked(nListIndex);
                    ApplySurfaceKV3(i, pSurface);
                }
            }
        }
    }
    return file.m_bLoaded;
}
