// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" and matched NewNode symbols:
//      server.dll:0x770400 / client.dll:0x724950 (354 B) CUtlMap<const char*, CUtlVector<unsigned char>*, int>::CTree::InsertAllowDuplicates (NewNode 0x777ac0 / 0x72ec40)
//      server.dll:0x7709f0 (354 B) CUtlMap<const char*, CEntityHandle, int>::CTree::InsertAllowDuplicates (NewNode 0x7787c0)
//      server.dll:0x826f60 / client.dll:0x852b90 (364 B) CUtlMap<const char*, CDecalEmitterSystem::DecalEntry, int>::CTree::InsertAllowDuplicates (NewNode 0x8279e0 / 0x854cf0)
//      server.dll:0x9d07c0 / client.dll:0x9278e0 (354 B) CUtlMap<const char*, CUtlVector<CItemLevelingDefinition>*, int>::CTree::InsertAllowDuplicates (NewNode 0x9d5740 / 0x92d9c0)
//      server.dll:0x9d0930 / client.dll:0x927a50 (354 B) CUtlMap<const char*, CEconSchemaSymbol, int>::CTree::InsertAllowDuplicates (NewNode 0x9d59a0 / 0x92dc20)
//      server.dll:0x9d0aa0 / client.dll:0x927bc0 (354 B) CUtlMap<const char*, CEconItemSetDefinition*, int>::CTree::InsertAllowDuplicates (NewNode 0x9d5c00 / 0x92de80)
#include <stdint.h>

#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"
#include "source2/decal_emitter_system.h"
#include "source2/econ_item_schema.h"

class CItemLevelingDefinition;
class CEconItemSetDefinition;

using StrKeyLess_t = bool (*)(const char* const&, const char* const&);

using ByteVecPtrMap_t = CUtlMap<const char*, CUtlVector<unsigned char>*, int, StrKeyLess_t>;
using ByteVecPtrTree_t = ByteVecPtrMap_t::CTree;

using EntityHandleNameMap_t = CUtlMap<const char*, CEntityHandle, int, StrKeyLess_t>;
using EntityHandleNameTree_t = EntityHandleNameMap_t::CTree;

using DecalEntryMap_t = CUtlMap<const char*, CDecalEmitterSystem::DecalEntry, int, StrKeyLess_t>;
using DecalEntryTree_t = DecalEntryMap_t::CTree;

using ItemLevelingVecMap_t = CUtlMap<const char*, CUtlVector<CItemLevelingDefinition>*, int, StrKeyLess_t>;
using ItemLevelingVecTree_t = ItemLevelingVecMap_t::CTree;

using EconSchemaSymbolMap_t = CUtlMap<const char*, CEconSchemaSymbol, int, StrKeyLess_t>;
using EconSchemaSymbolTree_t = EconSchemaSymbolMap_t::CTree;

using EconItemSetMap_t = CUtlMap<const char*, CEconItemSetDefinition*, int, StrKeyLess_t>;
using EconItemSetTree_t = EconItemSetMap_t::CTree;

extern template int ByteVecPtrTree_t::NewNode(const ByteVecPtrMap_t::Node_t* pCopyFrom);
extern template void ByteVecPtrTree_t::InsertRebalance(int elem);

extern template int EntityHandleNameTree_t::NewNode(const EntityHandleNameMap_t::Node_t* pCopyFrom);
extern template void EntityHandleNameTree_t::InsertRebalance(int elem);

extern template int DecalEntryTree_t::NewNode(const DecalEntryMap_t::Node_t* pCopyFrom);
extern template void DecalEntryTree_t::InsertRebalance(int elem);

extern template int ItemLevelingVecTree_t::NewNode(const ItemLevelingVecMap_t::Node_t* pCopyFrom);
extern template void ItemLevelingVecTree_t::InsertRebalance(int elem);

extern template int EconSchemaSymbolTree_t::NewNode(const EconSchemaSymbolMap_t::Node_t* pCopyFrom);
extern template void EconSchemaSymbolTree_t::InsertRebalance(int elem);

extern template int EconItemSetTree_t::NewNode(const EconItemSetMap_t::Node_t* pCopyFrom);
extern template void EconItemSetTree_t::InsertRebalance(int elem);

template <>
int ByteVecPtrTree_t::InsertAllowDuplicates(const ByteVecPtrMap_t::Node_t& value) {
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
int EntityHandleNameTree_t::InsertAllowDuplicates(const EntityHandleNameMap_t::Node_t& value) {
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
int DecalEntryTree_t::InsertAllowDuplicates(const DecalEntryMap_t::Node_t& value) {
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
int ItemLevelingVecTree_t::InsertAllowDuplicates(const ItemLevelingVecMap_t::Node_t& value) {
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
int EconSchemaSymbolTree_t::InsertAllowDuplicates(const EconSchemaSymbolMap_t::Node_t& value) {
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
int EconItemSetTree_t::InsertAllowDuplicates(const EconItemSetMap_t::Node_t& value) {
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
