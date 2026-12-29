// src: AssertSiteInfo_t at server.dll:0xe1bb28 ("DataDescSchemaInit",
//      "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\baseentity_shared.cpp", line 810,
//      "V_strcmp( pDataMap->dataClassName, pCodeClass ) == 0");
//      str "Entity class %s does not have its own datadesc (uses %s)\n", "<no class info>";
//      CUtlRBTree<ImportedDesc_t, uint16_t>::NewNode matched at server.dll:0x3c4250;
//      server.dll:0x3a4b60 (906 B), client.dll:0x25adb0 (906 B).

#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier0/dbg.h"
#include "source2/client_entities.h"
#include "source2/entity_class_init.h"
#include "source2/tier1/utlrbtree.h"

struct ImportedDesc_t {
    datamap_t* m_pDataMap;   // +0x00
    CEntityClass* m_pClass;  // +0x08
    bool m_bImported;        // +0x10
};
static_assert(sizeof(ImportedDesc_t) == 0x18, "ImportedDesc_t size");

bool ImportedDescLess(const ImportedDesc_t& a, const ImportedDesc_t& b); // src: server.dll:0x3a4510

extern bool g_bDataDescSchemaInitialized; // src: server.dll:0x125bad8, client.dll:0x11233d8
void ImportEntityDataDesc(CEntityClass* pClass, datamap_t* pDataMap, int nOffset); // src: server.dll:0x3a46f0, client.dll:0x25a940

// src: public/tier1/utlrbtree.h Insert with Source 2 nMode parameter (same form as work/src/tus/tier1_rbtree_insert_mode.cpp;
//      kept out of utlrbtree.h so CEconItemSchema::GetHandleForTag keeps its out-of-line Insert call).
template <class T, class I, typename L, class M>
static inline I DataDesc_RBTree_InsertAt(CUtlRBTree<T, I, L, M>& tree, I parent, bool leftchild, const T& insert) {
    I newNode = tree.NewNode(&insert);
    tree.LinkToParent(newNode, parent, leftchild);
    tree.InsertRebalance(newNode);
    ++tree.m_NumElements;
    return newNode;
}

template <class T, class I, typename L, class M>
static inline bool DataDesc_RBTree_FindInsertionPosition(const CUtlRBTree<T, I, L, M>& tree, const T& insert,
                                                       bool bCheckForDuplicates, I& parent, bool& leftchild,
                                                       bool& bIsDuplicate) {
    I current = tree.m_Root;
    parent = CUtlRBTree<T, I, L, M>::InvalidIndex();
    leftchild = false;
    bIsDuplicate = false;
    while (current != CUtlRBTree<T, I, L, M>::InvalidIndex()) {
        parent = current;
        if (tree.m_LessFunc(insert, tree.Element(current))) {
            leftchild = true;
            current = tree.LeftChild(current);
        } else if (!bCheckForDuplicates || tree.m_LessFunc(tree.Element(current), insert)) {
            leftchild = false;
            current = tree.RightChild(current);
        } else {
            bIsDuplicate = true;
            return false;
        }
    }
    return true;
}

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::Insert(const T& insert, int nMode) {
    I parent = InvalidIndex();
    bool leftchild = false;
    bool bIsDuplicate = false;
    DataDesc_RBTree_FindInsertionPosition(*this, insert, nMode != 1, parent, leftchild, bIsDuplicate);
    if (bIsDuplicate) {
        if (nMode == 2) {
            Element(parent) = insert;
            return parent;
        }
        if (nMode == 0) {
            return DataDesc_RBTree_InsertAt(*this, parent, false, insert);
        }
        return parent;
    }
    return DataDesc_RBTree_InsertAt(*this, parent, leftchild, insert);
}

void DataDescSchemaInit() {
    for (CEntityClass* pClass = EntityClassInit::g_pEntityClassList; pClass != nullptr; pClass = pClass->m_pNext) {
        for (CEntityClass* pCur = pClass; pCur != nullptr;
             pCur = pCur->m_pBaseClassInfo ? pCur->m_pBaseClassInfo->m_pEntityClass : nullptr) {
            const char* pCodeClass = pCur->m_pClassInfo ? pCur->m_pClassInfo->m_pszClassName : "<no class info>";
            if (pCodeClass && pCodeClass[0]) {
                datamap_t* pDataMap = pCur->m_pClassInfo->m_pDataDescMap;
                if (pDataMap) {
                    if (strcmp(pDataMap->dataClassName, pCodeClass) != 0) {
                        static AssertSiteState_t s_AssertState;
                        static const AssertSiteInfo_t s_AssertInfo = {
                            &s_AssertState,
                            nullptr,
                            "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\baseentity_shared.cpp",
                            __FUNCTION__,
                            "V_strcmp( pDataMap->dataClassName, pCodeClass ) == 0",
                            "810",
                            0x14
                        };
                        if (AssertMsg_ConditionFailed(&s_AssertInfo, "Entity class %s does not have its own datadesc (uses %s)\n", pCodeClass, pDataMap->dataClassName)) {
                            __debugbreak();
                        }
                    }
                }
            }
        }
    }

    CUtlRBTree<ImportedDesc_t, uint16_t> importedDescs(512, 512, ImportedDescLess);
    for (CEntityClass* pClass = EntityClassInit::g_pEntityClassList; pClass != nullptr; pClass = pClass->m_pNext) {
        datamap_t* pDataMap = pClass->m_pClassInfo->m_pDataDescMap;
        if (pDataMap) {
            ImportedDesc_t desc;
            desc.m_pDataMap = pDataMap;
            desc.m_pClass = pClass;
            desc.m_bImported = false;
            importedDescs.Insert(desc);
        }
    }

    for (CEntityClass* pClass = EntityClassInit::g_pEntityClassList; pClass != nullptr; pClass = pClass->m_pNext) {
        datamap_t* pDataMap = pClass->m_pClassInfo->m_pDataDescMap;
        if (pDataMap) {
            ImportEntityDataDesc(pClass, pDataMap, 0);
        }
    }

    g_bDataDescSchemaInitialized = true;
}
