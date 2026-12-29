// src: guess - sorts registered ServerClass entries alphabetically via CUtlMap,
//      assigns sequential class IDs and formatted ID strings, links m_pNext, and
//      publishes the sorted list head through *g_ppServerClassHead.
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

class ServerClass {
public:
    const char* m_pNetworkName;
    ServerClass* m_pNext;
    void* m_pClassInfo;
    void* m_pSerializer;
    void* m_pBaseline;
    void* m_pBinding;
    int m_nClassID;
    int m_nBaselineIndex;
    CUtlString m_Name;
};
static_assert(sizeof(ServerClass) == 0x40, "ServerClass size");

extern ServerClass** g_ppServerClassHead; // server.dll:0x11f6a98

class CSource2EntitySystem;

void BuildSortedNetworkClassList(CSource2EntitySystem*, CUtlMap<const char*, ServerClass*, int>& mapClasses) {
    ServerClass* pHead = (mapClasses.FirstInorder() != mapClasses.InvalidIndex())
        ? mapClasses[mapClasses.FirstInorder()]
        : nullptr;

    int nClassId = 0;
    int i = mapClasses.FirstInorder();
    while (i != mapClasses.InvalidIndex()) {
        ServerClass* pClass = mapClasses[i];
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

    *g_ppServerClassHead = pHead;
}
