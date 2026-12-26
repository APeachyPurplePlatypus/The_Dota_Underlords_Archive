// src: str "CUtlRBTree<struct CUtlMap<class CUtlStringToken,class CUtlString,int,bool (__cdecl*)(class CUtlStringToken const &,class CUtlStringToken const &)>::Node_t,int,..." (client.dll 0xcad510)
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// client.dll:0xa57b50 CUtlRBTree<CUtlMap<CUtlStringToken,CUtlString,int,...>::Node_t,int,...>::NewNode (599 B, chained)
// CUtlStringToken is the 4-byte release-layout hash (node stride 0x20 = 0x10 links + 0x10 data).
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

class CUtlStringToken {
public:
    CUtlStringToken() : m_nHashCode(0) {}
    uint32_t m_nHashCode;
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

typedef CUtlMap<CUtlStringToken, CUtlString, int, bool (*)(CUtlStringToken const&, CUtlStringToken const&)> StringTokenMap_t;
template int CUtlRBTree<StringTokenMap_t::Node_t, int, StringTokenMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<StringTokenMap_t::Node_t, int>, int> >::NewNode(StringTokenMap_t::Node_t const*);
