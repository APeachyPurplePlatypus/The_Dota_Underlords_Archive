// src: str "CUtlRBTree<struct CUtlMap<class CUtlSymbolLarge,class CUtlVector<class CEntityHandle,class CUtlMemory<class CEntityHandle,int> > *,unsigned short,bool (__cdecl*)(...)>::Node_t,unsigned short,...>::NewNode" (client.dll 0xcad200)
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// client.dll:0xa57db0 CUtlRBTree<CUtlMap<CUtlSymbolLarge,CUtlVector<CEntityHandle>*,unsigned short,...>::Node_t,...>::NewNode (618 B, chained)

#include <stdint.h>
#include "../../include/source2/tier1/utlvector.h"
#include "../../include/source2/tier1/utlrbtree.h"

class CEntityHandle;

// src: RTTI CUtlSymbolLarge (client.dll 0xcad200 name string); one pointer, zeroed by its constructor
class CUtlSymbolLarge {
public:
    CUtlSymbolLarge() : m_pString(nullptr) {}
    CUtlSymbolLarge(const CUtlSymbolLarge& src) : m_pString(src.m_pString) {}
    const char* m_pString;
};
static_assert(sizeof(CUtlSymbolLarge) == 8, "size");

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(K const&, K const&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };
    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

typedef CUtlMap<CUtlSymbolLarge, CUtlVector<CEntityHandle, CUtlMemory<CEntityHandle, int> >*, unsigned short, bool (*)(CUtlSymbolLarge const&, CUtlSymbolLarge const&)> SymbolVectorMap_t;
template unsigned short CUtlRBTree<SymbolVectorMap_t::Node_t, unsigned short, SymbolVectorMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<SymbolVectorMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(SymbolVectorMap_t::Node_t const*);
