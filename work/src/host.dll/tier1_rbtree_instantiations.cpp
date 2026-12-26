// src: str (`C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h` / `utllinkedlist.h`; the shipped __FUNCTION__ text of each
//            instance gives the full template argument list), host.dll; one explicit instantiation per distinct real type list.
// Element types are declared under their shipped names; members are typed unk<hexoffset> sized from the node stride
// seen in the instance (no schema entry exists for them). Built with MSVC 14.29.30037 --profile valve, no extra flags.

#include <stdint.h>
#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/tier1/utllinkedlist.h"

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int) {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};
class CDefCaselessCUtlStringLess { public: CDefCaselessCUtlStringLess() {} };
class CVisibilityCacheEntryLess { public: CVisibilityCacheEntryLess() {} };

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

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    int m_Size;
    A m_Memory;
};
template <class T>
class CHandle {
public:
    uint32_t m_Index;
    CHandle() : m_Index(0xffffffffu) {}
};
template <class K, class V> class CUtlKeyValuePair;
template <class T> class CSerializerHandle_t;
template <class T, int N> struct CWorkListTransient { struct InternalInfo_t; };
template <class K, class V> struct CAsyncDataCache { struct DataContainer_t; };
namespace panorama { template <class T> class CPanelPtr; }
struct IDACGameManager {
public:
class IChangeHandler;
};
template unsigned short CUtlRBTree<class IDACGameManager::IChangeHandler *,unsigned short,bool (*)(class IDACGameManager::IChangeHandler * const &,class IDACGameManager::IChangeHandler * const &),class CUtlMemory<struct UtlRBTreeNode_t<class IDACGameManager::IChangeHandler *,unsigned short>,unsigned short>>::NewNode(class IDACGameManager::IChangeHandler * const*);
