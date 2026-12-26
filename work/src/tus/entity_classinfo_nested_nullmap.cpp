// src: RTTI + str (all 10 unbound 2-level null-map-name concrete entity GetEntityClassInfo() getters
//                  across client.dll [5] + server.dll [5], 311 B each; skips already-bound server.dll:0x09bde0);
//      disasm server.dll:0x09bde0 (311 B), client.dll:0x074150 (311 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics-).

#include <stddef.h>
#include <stdint.h>

struct datamap_t;
struct CEntityClass;

namespace EntityClassInfoNestedNullMap {

struct EntClassInfo_t {
    const char* m_pszDesignerName;    // +0x00
    const char* m_pszClassName;       // +0x08
    const char* m_pszDescription;     // +0x10
    CEntityClass* m_pEntityClass;     // +0x18
    EntClassInfo_t* m_pBaseClassInfo; // +0x20
    datamap_t* m_pDataDescMap;        // +0x28
    datamap_t* m_pPredDescMap;        // +0x30
};
static_assert(offsetof(EntClassInfo_t, m_pEntityClass) == 0x18, "m_pEntityClass offset");
static_assert(offsetof(EntClassInfo_t, m_pBaseClassInfo) == 0x20, "m_pBaseClassInfo offset");
static_assert(sizeof(EntClassInfo_t) == 0x38, "EntClassInfo_t size");

template <EntClassInfo_t* (*pfnParent)()>
struct CEntClassInfoNestedT : EntClassInfo_t {
    CEntClassInfoNestedT(
        const char* pszDesignerName,
        const char* pszClassName,
        datamap_t* pDataMap,
        datamap_t* pPredMap) {
        m_pszDesignerName = pszDesignerName;
        m_pszClassName = pszClassName;
        m_pszDescription = pszClassName;
        m_pEntityClass = nullptr;
        m_pBaseClassInfo = pfnParent();
        m_pDataDescMap = pDataMap;
        m_pPredDescMap = pPredMap;
    }
};

extern EntClassInfo_t* GetRootEntityClassInfo();
extern datamap_t g_DataMapDerived;
extern datamap_t g_PredMapDerived;
extern datamap_t g_DataMapBase;
extern datamap_t g_PredMapBase;

#define DEFINE_NESTED_NULLMAP_CLASSINFO(Ident, ClassName, BaseMap, BaseClass) \
    EntClassInfo_t* GetBaseClassInfo_##Ident() { \
        static CEntClassInfoNestedT<GetRootEntityClassInfo> s_BaseInfo( \
            BaseMap, BaseClass, &g_DataMapBase, &g_PredMapBase); \
        return &s_BaseInfo; \
    } \
    EntClassInfo_t* GetEntityClassInfo_##Ident() { \
        static CEntClassInfoNestedT<GetBaseClassInfo_##Ident> s_ClassInfo( \
            nullptr, ClassName, &g_DataMapDerived, &g_PredMapDerived); \
        return &s_ClassInfo; \
    }

// client.dll (5 unbound rows)
DEFINE_NESTED_NULLMAP_CLASSINFO(C_BaseClientUIEntity, "C_BaseClientUIEntity", "basemodelentity", "C_BaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(C_BaseToggle, "C_BaseToggle", "basemodelentity", "C_BaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(C_ModelPointEntity, "C_ModelPointEntity", "basemodelentity", "C_BaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(C_FuncBrush, "C_FuncBrush", "basemodelentity", "C_BaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(C_Breakable, "C_Breakable", "basemodelentity", "C_BaseModelEntity")

// server.dll (5 unbound rows)
DEFINE_NESTED_NULLMAP_CLASSINFO(CBaseFlex, "CBaseFlex", "baseanimating_overlay", "CBaseAnimatingOverlay")
DEFINE_NESTED_NULLMAP_CLASSINFO(CBaseToggle, "CBaseToggle", "basemodelentity", "CBaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(CModelPointEntity, "CModelPointEntity", "basemodelentity", "CBaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(CServerOnlyModelEntity, "CServerOnlyModelEntity", "basemodelentity", "CBaseModelEntity")
DEFINE_NESTED_NULLMAP_CLASSINFO(CFuncAreaPortalBase, "CFuncAreaPortalBase", "basemodelentity", "CBaseModelEntity")

} // namespace EntityClassInfoNestedNullMap
