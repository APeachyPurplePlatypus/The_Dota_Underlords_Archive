// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" and matched NewNode symbols:
//      client.dll:0x3179f0 (378 B) CUtlMap<unsigned int, CSteamController::PendingHTTPRequest_t, unsigned short>::CTree::InsertAllowDuplicates (NewNode 0x317f80)
//      client.dll:0x3241d0 (378 B) CUtlMap<CFieldPath, unsigned char*, unsigned short>::CTree::InsertAllowDuplicates (NewNode 0x3246f0)
#include <stdint.h>

#include "source2/client_steam_controller.h"
#include "source2/predictioncopy.h"
#include "source2/tier1/utlmap.h"

using UIntKeyLess_t = bool (*)(const unsigned int&, const unsigned int&);
using FieldPathLess_t = bool (*)(const CFieldPath&, const CFieldPath&);

using PendingHTTPRequestMap_t =
    CUtlMap<unsigned int, CSteamController::PendingHTTPRequest_t, unsigned short, UIntKeyLess_t>;
using PendingHTTPRequestTree_t = PendingHTTPRequestMap_t::CTree;

using FieldPathPtrMap_t = CUtlMap<CFieldPath, unsigned char*, unsigned short, FieldPathLess_t>;
using FieldPathPtrTree_t = FieldPathPtrMap_t::CTree;

extern template unsigned short PendingHTTPRequestTree_t::NewNode(const PendingHTTPRequestMap_t::Node_t* pCopyFrom);
extern template void PendingHTTPRequestTree_t::InsertRebalance(unsigned short elem);

extern template unsigned short FieldPathPtrTree_t::NewNode(const FieldPathPtrMap_t::Node_t* pCopyFrom);
extern template void FieldPathPtrTree_t::InsertRebalance(unsigned short elem);

template <>
unsigned short PendingHTTPRequestTree_t::InsertAllowDuplicates(const PendingHTTPRequestMap_t::Node_t& value) {
    unsigned short parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        unsigned short current = Root();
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

    auto insertAt = [&](unsigned short p, bool isLeft) -> unsigned short {
        unsigned short node = NewNode(&value);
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
unsigned short FieldPathPtrTree_t::InsertAllowDuplicates(const FieldPathPtrMap_t::Node_t& value) {
    unsigned short parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        unsigned short current = Root();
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

    auto insertAt = [&](unsigned short p, bool isLeft) -> unsigned short {
        unsigned short node = NewNode(&value);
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
