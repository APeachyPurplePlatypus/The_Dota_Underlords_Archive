// src: public/tier1/utlrbtree.h, public/tier1/utldict.h
//      server.dll:0x297e90 (CChoreoScene::~CChoreoScene dict RBTree dtor, 69 B),
//      server.dll:0x76d7d0 (CUtlDict<bool, int>::Insert, 435 B),
//      server.dll:0x76de10 (CUtlDict<CGameEventGroupDesc*, int>::Insert, 435 B),
//      server.dll:0x76dfd0 & client.dll:0x720070 (CUtlDict<CGameEventMessageRegistration*, int>::Insert, 2x 435 B),
//      server.dll:0x7714d0 & client.dll:0x728ee0 (CUtlDict<CEntityClassNetworkInfo*, int>::Insert, 2x 435 B),
//      server.dll:0x772fb0 & client.dll:0x72b240 (CUtlDict<CEntityFactoryRegistration*, int>::Insert, 2x 435 B),
//      server.dll:0xa45930 (CUtlDict<CNavPlaceData*, int>::Insert, 435 B).
// Reconstructed Source 2 Translation Unit: tier1 direct-memory CUtlRBTree dtor & CUtlDict::Insert specializations
// Canonical recipe: area=tier1/game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/tier1_utldict_ops.h"

static char* DupDictKey(const char* pName) {
    if (!pName) {
        return nullptr;
    }
    size_t nLen = static_cast<int>(strlen(pName));
    char* pCopy = new char[nLen + 1];
    strcpy(pCopy, pName);
    return pCopy;
}

template <class V, class I>
I CUtlDict<V, I>::Insert(const char* pName, const V& elem) {
    Node_t node;
    node.key = DupDictKey(pName);
    node.elem = elem;
    return m_Elements.InsertInline(node);
}

template CUtlRBTreeDirect<ChoreoSceneDictEntry_t, int32_t>::~CUtlRBTreeDirect();
template int32_t CUtlDict<bool, int32_t>::Insert(const char*, const bool&);
template int32_t CUtlDict<CGameEventGroupDesc*, int32_t>::Insert(const char*, CGameEventGroupDesc* const&);
template int32_t CUtlDict<CGameEventMessageRegistration*, int32_t>::Insert(const char*, CGameEventMessageRegistration* const&);
template int32_t CUtlDict<CEntityClassNetworkInfo*, int32_t>::Insert(const char*, CEntityClassNetworkInfo* const&);
template int32_t CUtlDict<CEntityFactoryRegistration*, int32_t>::Insert(const char*, CEntityFactoryRegistration* const&);
template int32_t CUtlDict<CNavPlaceData*, int32_t>::Insert(const char*, CNavPlaceData* const&);
