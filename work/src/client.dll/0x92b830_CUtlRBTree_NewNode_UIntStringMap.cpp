// src: str "CUtlRBTree<struct CUtlMap<unsigned int,class CUtlString,int,bool (__cdecl*)(unsigned int const &,unsigned int const &)>::Node_t,int,...>::NewNode"
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// client.dll:0x92b830 CUtlRBTree<CUtlMap<unsigned int,CUtlString,int,...>::Node_t,int,...>::NewNode (596 B, chained)
// CUtlString copy constructor routes through CUtlString::Set (FUN_00bf7c40).

#include <stdint.h>
#include "../../include/source2/tier1/utlrbtree.h"

class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    CUtlString(const CUtlString& src) : m_pString(nullptr) { Set(src.Get()); } // src: FUN_00bf7c40 (Set)
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue); // src: client.dll:0xbf7c40
    char* m_pString;
};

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

typedef CUtlMap<unsigned int, CUtlString, int, bool (*)(unsigned int const&, unsigned int const&)> UIntStringMap_t;
template int CUtlRBTree<UIntStringMap_t::Node_t, int, UIntStringMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<UIntStringMap_t::Node_t, int>, int> >::NewNode(UIntStringMap_t::Node_t const*);
