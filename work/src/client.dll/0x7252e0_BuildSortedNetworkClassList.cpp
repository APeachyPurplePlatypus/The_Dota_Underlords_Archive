// src: guess - sorts registered ClientClass entries alphabetically via CUtlMap,
//      assigns sequential class IDs and formatted ID strings, links m_pNext, and
//      publishes the sorted list head through *g_ppClientClassHead.
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

class ClientClass {
public:
    const char* m_pNetworkName;
    const char* m_pClassName;
    ClientClass* m_pNext;
    void* m_pClassData[6];
    int m_nClassID;
    int m_nBaselineIndex;
    CUtlString m_Name;
    bool m_bRegistered;
};
static_assert(sizeof(ClientClass) == 0x60, "ClientClass size");

extern ClientClass** g_ppClientClassHead; // client.dll:0x10b2fe0

class CSource2EntitySystem;

void BuildSortedNetworkClassList(CSource2EntitySystem*, CUtlMap<const char*, ClientClass*, int>& mapClasses) {
    ClientClass* pHead = (mapClasses.FirstInorder() != mapClasses.InvalidIndex())
        ? mapClasses[mapClasses.FirstInorder()]
        : nullptr;

    int nClassId = 0;
    int i = mapClasses.FirstInorder();
    while (i != mapClasses.InvalidIndex()) {
        ClientClass* pClass = mapClasses[i];
        pClass->m_nBaselineIndex = nClassId++;
        pClass->m_Name = CFmtStr("%d", pClass->m_nBaselineIndex).Access();

        int iNext = mapClasses.NextInorder(i);
        if (iNext != mapClasses.InvalidIndex()) {
            pClass->m_pNext = mapClasses[iNext];
        } else {
            pClass->m_pNext = nullptr;
        }
        i = iNext;
    }

    *g_ppClientClassHead = pHead;
}
