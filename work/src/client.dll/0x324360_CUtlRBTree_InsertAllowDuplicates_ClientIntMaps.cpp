// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" and matched NewNode symbols:
//      client.dll:0x324360 (354 B) CUtlMap<const char*, datamap_t*, int>::CTree::InsertAllowDuplicates (NewNode 0x324dc0)
//      client.dll:0x835b50 (354 B) CUtlMap<const char*, ECameraType, int>::CTree::InsertAllowDuplicates (NewNode 0x837370)
//      client.dll:0x835d60 (354 B) CUtlMap<const char*, kbutton_t*, int>::CTree::InsertAllowDuplicates (NewNode 0x8375d0)
//      client.dll:0x8b79f0 (363 B) CUtlRBTree<CHudCloseCaption::CaptionRepeat, int>::InsertAllowDuplicates (NewNode 0x8b8bf0)
//      client.dll:0x9232c0 (354 B) CUtlMap<unsigned int, uint64_t, int>::CTree::InsertAllowDuplicates (NewNode 0x92b5d0)
//      client.dll:0x923430 (354 B) CUtlMap<unsigned int, CUtlString, int>::CTree::InsertAllowDuplicates (NewNode 0x92b830)
#include <stdint.h>

#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

struct datamap_t;
struct kbutton_t;
enum ECameraType : int;

class CHudCloseCaption {
public:
    struct CaptionRepeat {
        uint64_t m_nToken;
        int32_t m_nIndex;
        int32_t m_nTime;
        int32_t m_nCount;
        int32_t m_nFlags;
    };
    static_assert(sizeof(CaptionRepeat) == 0x18, "CaptionRepeat size");
};

using StrKeyLess_t = bool (*)(const char* const&, const char* const&);
using UIntKeyLess_t = bool (*)(const unsigned int&, const unsigned int&);
using CaptionRepeatLess_t = bool (*)(const CHudCloseCaption::CaptionRepeat&, const CHudCloseCaption::CaptionRepeat&);

using DatamapPtrMap_t = CUtlMap<const char*, datamap_t*, int, StrKeyLess_t>;
using DatamapPtrTree_t = DatamapPtrMap_t::CTree;

using CameraTypeMap_t = CUtlMap<const char*, ECameraType, int, StrKeyLess_t>;
using CameraTypeTree_t = CameraTypeMap_t::CTree;

using KButtonMap_t = CUtlMap<const char*, kbutton_t*, int, StrKeyLess_t>;
using KButtonTree_t = KButtonMap_t::CTree;

using CaptionRepeatTree_t = CUtlRBTree<
    CHudCloseCaption::CaptionRepeat,
    int,
    CaptionRepeatLess_t,
    CUtlMemory<UtlRBTreeNode_t<CHudCloseCaption::CaptionRepeat, int>, int>>;

using UInt64Map_t = CUtlMap<unsigned int, uint64_t, int, UIntKeyLess_t>;
using UInt64Tree_t = UInt64Map_t::CTree;

using UIntStringMap_t = CUtlMap<unsigned int, CUtlString, int, UIntKeyLess_t>;
using UIntStringTree_t = UIntStringMap_t::CTree;

extern template int DatamapPtrTree_t::NewNode(const DatamapPtrMap_t::Node_t* pCopyFrom);
extern template void DatamapPtrTree_t::InsertRebalance(int elem);

extern template int CameraTypeTree_t::NewNode(const CameraTypeMap_t::Node_t* pCopyFrom);
extern template void CameraTypeTree_t::InsertRebalance(int elem);

extern template int KButtonTree_t::NewNode(const KButtonMap_t::Node_t* pCopyFrom);
extern template void KButtonTree_t::InsertRebalance(int elem);

extern template int CaptionRepeatTree_t::NewNode(const CHudCloseCaption::CaptionRepeat* pCopyFrom);
extern template void CaptionRepeatTree_t::InsertRebalance(int elem);

extern template int UInt64Tree_t::NewNode(const UInt64Map_t::Node_t* pCopyFrom);
extern template void UInt64Tree_t::InsertRebalance(int elem);

extern template int UIntStringTree_t::NewNode(const UIntStringMap_t::Node_t* pCopyFrom);
extern template void UIntStringTree_t::InsertRebalance(int elem);

template <>
int DatamapPtrTree_t::InsertAllowDuplicates(const DatamapPtrMap_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

template <>
int CameraTypeTree_t::InsertAllowDuplicates(const CameraTypeMap_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

template <>
int KButtonTree_t::InsertAllowDuplicates(const KButtonMap_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

template <>
int CaptionRepeatTree_t::InsertAllowDuplicates(const CHudCloseCaption::CaptionRepeat& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

template <>
int UInt64Tree_t::InsertAllowDuplicates(const UInt64Map_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

template <>
int UIntStringTree_t::InsertAllowDuplicates(const UIntStringMap_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}
