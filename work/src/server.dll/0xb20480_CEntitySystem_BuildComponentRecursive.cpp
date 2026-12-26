// src: str "CEntitySystem::BuildComponentRecursive" (server.dll:0xb20480, client.dll:0xa4e560)
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_class_init.h"
#include "source2/entity_common.h"

extern int LOG_ENTITYSYSTEM;

struct ComponentDesc_t {
    ComponentDesc_t* m_pBase;
    void* m_pReserved08;
    ComponentDesc_t* m_pBaseDesc;
    const char* m_pszName;
    void* m_pReserved20;
    void* m_pReserved28;
    int m_nIndex;
    uint8_t m_nFlags;
    uint8_t m_bReserved35[0x3b];
    ComponentDesc_t* m_pParent;
};
static_assert(offsetof(ComponentDesc_t, m_pBaseDesc) == 0x10, "layout");
static_assert(offsetof(ComponentDesc_t, m_pszName) == 0x18, "layout");
static_assert(offsetof(ComponentDesc_t, m_nIndex) == 0x30, "layout");
static_assert(offsetof(ComponentDesc_t, m_nFlags) == 0x34, "layout");
static_assert(offsetof(ComponentDesc_t, m_pParent) == 0x70, "layout");

class CEntityComponentHelper {
public:
    virtual ~CEntityComponentHelper() = default;
    void* m_pOwner;
    ComponentDesc_t* m_pDesc;
};
static_assert(offsetof(CEntityComponentHelper, m_pDesc) == 0x10, "layout");

struct ComponentMapNode_t {
    void* m_pKey;
    void* m_pMeta;
    CEntityComponentHelper* m_pHelper;
};
static_assert(sizeof(ComponentMapNode_t) == 0x18, "layout");

struct CEntitySystemBuild : public CEntitySystem {
    bool BuildComponentRecursive(
        CEntityClass* pClass,
        bool* pSeenComponents,
        const char* pszComponentName,
        size_t nOffset,
        int* pHelperCount,
        CEntityClass::ComponentHelper_t* pHelpers,
        const bool* pDerivedContained,
        int nComponentIndex);
};

bool CEntitySystemBuild::BuildComponentRecursive(
    CEntityClass* pClass,
    bool* pSeenComponents,
    const char* pszComponentName,
    size_t nOffset,
    int* pHelperCount,
    CEntityClass::ComponentHelper_t* pHelpers,
    const bool* pDerivedContained,
    int nComponentIndex) {
    if (pSeenComponents[nComponentIndex]) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITYSYSTEM, LS_HIGHEST_SEVERITY)) {
            const char* pszClassName = pClass->m_designerName.String();
            LeafCodeInfo_t codeInfo(
                "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\entitysystem.cpp",
                0xaa8,
                "CEntitySystem::BuildComponentRecursive");
            LoggingSystem_Log(
                LOG_ENTITYSYSTEM,
                LS_HIGHEST_SEVERITY,
                codeInfo,
                "Multiple components in same entity instance not supported (%s in class %s)\n",
                pszComponentName,
                pszClassName);
        }
    }

    pSeenComponents[nComponentIndex] = true;

    if (nOffset >= 0xffff) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITYSYSTEM, LS_HIGHEST_SEVERITY)) {
            LeafCodeInfo_t codeInfo(
                "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\entitysystem.cpp",
                0xaaf,
                "CEntitySystem::BuildComponentRecursive");
            LoggingSystem_Log(
                LOG_ENTITYSYSTEM,
                LS_HIGHEST_SEVERITY,
                codeInfo,
                "The entity instance is too large for type %s! Make more components referenced!\n",
                pszComponentName);
        }
    }

    pClass->m_ComponentOffsets[nComponentIndex].m_nOffset = static_cast<uint16_t>(nOffset);

    ComponentMapNode_t* pNodes = static_cast<ComponentMapNode_t*>(m_entityComponentHelpers.m_Elements.m_pMemory);
    CEntityComponentHelper* pHelper = pNodes[static_cast<uint16_t>(nComponentIndex)].m_pHelper;

    if (pHelpers) {
        pHelpers[*pHelperCount].m_nOffset = nOffset;
        pHelpers[*pHelperCount].m_pComponentHelper = pHelper;
        (*pHelperCount)++;
    }

    bool bContained = (pHelper->m_pDesc->m_nFlags & 1) != 0;
    if (pDerivedContained && *pDerivedContained != bContained) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITYSYSTEM, LS_HIGHEST_SEVERITY)) {
            LeafCodeInfo_t codeInfo(
                "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\entitysystem.cpp",
                0xac4,
                "CEntitySystem::BuildComponentRecursive");
            LoggingSystem_Log(
                LOG_ENTITYSYSTEM,
                LS_HIGHEST_SEVERITY,
                codeInfo,
                "Base component class %s needs to have the same contained / referenced rules as its derived classes!\n",
                pszComponentName);
        }
    }

    ComponentDesc_t* pParent = pHelper->m_pDesc->m_pParent;
    if (pParent) {
        ComponentDesc_t* pBase = pParent->m_pBaseDesc;
        int nUnusedHelperCount;
        BuildComponentRecursive(
            pClass,
            pSeenComponents,
            pBase->m_pszName,
            nOffset,
            &nUnusedHelperCount,
            nullptr,
            &bContained,
            pBase->m_nIndex);
    }

    return true;
}
