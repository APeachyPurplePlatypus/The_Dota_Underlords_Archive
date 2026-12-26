// src: server.dll @ 0x001360 (435 B), 0x0016d0 (587 B), 0x055520 (580 B), 0x052a00 (594 B),
//                   0x3cd3b0 (560 B), 0x3df760 (553 B), 0x09fb90 (695 B), 0x0b4b70 (688 B),
//                   0x3bf410 (702 B), 0x9da8f0 (681 B);
//      client.dll @ 0x2fd6b0 (688 B), 0x001340, 0x001cb0, 0x026050, 0x0232a0, 0x286d80,
//                   0x29a540, 0x07d7f0, 0x28b2d0, 0x27e380, 0x308ce0
// Reconstructed Source 2 `CEntityClass` + `EntClassInfo_t` static registration initializers
// (`LINK_ENTITY_TO_CLASS` / `ENTCLASS_REGISTER` / `GetEntityClass()`), matching 769 unique open
// functions (483,551 B) across `server.dll` (661 / 418,351 B) + `client.dll` (108 / 65,200 B).
// Compiled with MSVC 14.16 `/O2 /Ob2 /d2OptimizeMagicStatics-`.

#include <stddef.h>
#include <stdint.h>
#include <emmintrin.h>

struct datamap_t;
struct ScriptClassDesc_t;
struct CEntityClass;

extern CEntityClass* g_pEntityClassList;

struct EntClassInfo_t {
    const char* m_pszDesignerName;
    const char* m_pszClassName;
    const char* m_pszDescription;
    CEntityClass* m_pEntityClass;
    EntClassInfo_t* m_pBaseClassInfo;
    datamap_t* m_pDataDescMap;
    datamap_t* m_pPredDescMap;
};
static_assert(sizeof(EntClassInfo_t) == 0x38, "EntClassInfo_t size mismatch");

template <typename BaseClass>
struct CEntClassInfoInitT : EntClassInfo_t {
    CEntClassInfoInitT(const char* pszDesignerName, const char* pszClassName,
                       const char* pszDescription,
                       datamap_t* pDataMap, datamap_t* pPredMap) {
        m_pEntityClass = nullptr;
        m_pszDesignerName = pszDesignerName;
        m_pszClassName = pszClassName;
        m_pszDescription = pszDescription;
        m_pBaseClassInfo = BaseClass::GetEntityClassInfo();
        m_pDataDescMap = pDataMap;
        m_pPredDescMap = pPredMap;
    }
};

template <typename T>
struct CUtlVectorRaw {
    CUtlVectorRaw() {
        m_Size = 0;
        m_pMemory = nullptr;
        m_nAllocationCount = 0;
        m_nGrowSize = 0;
    }
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CUtlVectorRaw<uint16_t>) == 0x18, "CUtlVectorRaw size mismatch");

struct EntityClassScriptPair_t {
    EntityClassScriptPair_t() : m_pScriptDesc(nullptr), m_pScriptFunctions(nullptr) {}
    ScriptClassDesc_t* m_pScriptDesc;
    void* m_pScriptFunctions;
};

struct EntityClassSubPair_t {
    EntityClassSubPair_t() : m_pFirst(nullptr), m_pSecond(nullptr) {}
    void* m_pFirst;
    void* m_pSecond;
};

static const __m128i kDefaultSubclassHeader = _mm_set_epi64x(9, 0);

struct CEntityClass {
    CEntityClass()
        : m_pBindingInfo(nullptr),
          m_nBindingFlags(0),
          m_vecComponentOffsets(),
          m_vecHelperBindings(),
          m_vSubclassHeader(kDefaultSubclassHeader),
          m_SubTableRange(),
          m_nSubTableKey(0),
          m_nSubTableCount(0),
          m_SubTableTail(),
          m_vecInputDescriptors(),
          m_vecOutputDescriptors(),
          m_nClassIndex(-1) {
        m_ScriptPair.m_pScriptDesc = nullptr;
        m_ScriptPair.m_pScriptFunctions = nullptr;
        m_pBaseClassInfo = nullptr;
        m_pClassInfo = nullptr;
        m_nFlags = 0;
        m_pNext = g_pEntityClassList;
        g_pEntityClassList = this;
        m_nScriptFuncCount = 0;
        m_pScriptData = nullptr;
        m_nScriptDataCount = 0;
        m_pResourceManifest = nullptr;
    }

    ~CEntityClass();

    EntityClassScriptPair_t m_ScriptPair;          // +0x00..+0x10
    int32_t m_nScriptFuncCount;                    // +0x10
    void* m_pScriptData;                           // +0x18
    int32_t m_nScriptDataCount;                    // +0x20
    void* m_pNetworkClass;                         // +0x28
    EntClassInfo_t* m_pClassInfo;                  // +0x30
    EntClassInfo_t* m_pBaseClassInfo;              // +0x38
    void* m_pBindingInfo;                          // +0x40
    int32_t m_nFlags;                              // +0x48
    int32_t m_nBindingFlags;                       // +0x4c
    CUtlVectorRaw<uint16_t> m_vecComponentOffsets; // +0x50..+0x68
    CUtlVectorRaw<void*> m_vecHelperBindings;      // +0x68..+0x80
    __m128i m_vSubclassHeader;                     // +0x80..+0x90 ({0, 0, 9, 0})
    EntityClassSubPair_t m_SubTableRange;          // +0x90..+0xa0
    uint64_t m_nSubTableKey;                       // +0xa0
    int64_t m_nSubTableCount;                      // +0xa8
    EntityClassSubPair_t m_SubTableTail;           // +0xb0..+0xc0
    CUtlVectorRaw<void*> m_vecInputDescriptors;    // +0xc0..+0xd8
    CUtlVectorRaw<void*> m_vecOutputDescriptors;   // +0xd8..+0xf0
    int32_t m_nClassIndex;                         // +0xf0
    CEntityClass* m_pNext;                         // +0xf8
    void* m_pSubclassVData;                        // +0x100
    void* m_pResourceManifest;                     // +0x108
};

static_assert(sizeof(CEntityClass) == 0x110, "CEntityClass size mismatch");
static_assert(offsetof(CEntityClass, m_pClassInfo) == 0x30, "m_pClassInfo offset");
static_assert(offsetof(CEntityClass, m_vecComponentOffsets) == 0x50, "m_vecComponentOffsets offset");
static_assert(offsetof(CEntityClass, m_vSubclassHeader) == 0x80, "m_vSubclassHeader offset");
static_assert(offsetof(CEntityClass, m_vecInputDescriptors) == 0xc0, "m_vecInputDescriptors offset");
static_assert(offsetof(CEntityClass, m_vecOutputDescriptors) == 0xd8, "m_vecOutputDescriptors offset");
static_assert(offsetof(CEntityClass, m_nClassIndex) == 0xf0, "m_nClassIndex offset");
static_assert(offsetof(CEntityClass, m_pNext) == 0xf8, "m_pNext offset");
static_assert(offsetof(CEntityClass, m_pResourceManifest) == 0x108, "m_pResourceManifest offset");

extern EntClassInfo_t* GetExternalBaseClassInfo();
extern ScriptClassDesc_t* GetExternalScriptDesc();
extern datamap_t g_DataMapDerived;
extern datamap_t g_PredMapDerived;
extern datamap_t g_DataMapBase;
extern datamap_t g_PredMapBase;

struct CExternalBase {
    static EntClassInfo_t* GetEntityClassInfo() { return GetExternalBaseClassInfo(); }
};

template <int TAG>
struct CBaseNamed {
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_clientui_world_panel",
            "CPointClientUIWorldPanel",
            "CPointClientUIWorldPanel",
            &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};

template <int TAG>
struct CBaseNullDesigner {
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr,
            "CGameRulesProxy",
            "CGameRulesProxy",
            &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};

template <int TAG>
struct CBaseWithDesc {
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_tonemap_controller",
            "CTonemapController2",
            "Entity for controlling tonemap values from the map.",
            &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};

extern CEntityClass* g_pCache_435;
extern CEntityClass* g_pCache_587;
extern CEntityClass* g_pCache_580;
extern CEntityClass* g_pCache_594;
extern CEntityClass* g_pCache_560;
extern CEntityClass* g_pCache_553;
extern CEntityClass* g_pCache_695;
extern CEntityClass* g_pCache_688a;
extern CEntityClass* g_pCache_688b;
extern CEntityClass* g_pCache_702;
extern CEntityClass* g_pCache_681;

// 1. 435 B (server.dll:0x001360) — void dyninit, out-of-line GetEntityClassInfo()
void InitEntityClass_435() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_435;
    if (!pCached) {
        EntClassInfo_t* pInfo = GetExternalBaseClassInfo();
        g_pCache_435 = &s_class;
        s_class.m_pBaseClassInfo = pInfo->m_pBaseClassInfo;
        s_class.m_pClassInfo = pInfo;
        pInfo->m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        pCached = &s_class;
    }
    g_pCache_435 = pCached;
}

// 2. 587 B (server.dll:0x0016d0) — void dyninit, 1-level inline named ClassInfo
void InitEntityClass_587() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_587;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_clientui_dialog", "CPointClientUIDialog", "CPointClientUIDialog",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_587 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        pCached = &s_class;
    }
    g_pCache_587 = pCached;
}

// 3. 580 B (server.dll:0x055520) — void dyninit, 1-level inline null-designer ClassInfo
void InitEntityClass_580() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_580;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CBaseAbstract", "CBaseAbstract",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_580 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        pCached = &s_class;
    }
    g_pCache_580 = pCached;
}

// 4. 594 B (server.dll:0x052a00) — void dyninit, 1-level inline ClassInfo with distinct description
void InitEntityClass_594() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_594;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_time_of_day", "CEnvTimeOfDay2", "Entity for controlling time of day and weather effects",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_594 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        pCached = &s_class;
    }
    g_pCache_594 = pCached;
}

// 5. 560 B (server.dll:0x3cd3b0) — returns CEntityClass*, 1-level inline named ClassInfo
CEntityClass* GetEntityClass_560() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_560;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "ent_name", "CEntClass", "CEntClass",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_560 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}

// 6. 553 B (server.dll:0x3df760) — returns CEntityClass*, 1-level inline null-designer ClassInfo
CEntityClass* GetEntityClass_553() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_553;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CGameRulesProxy", "CGameRulesProxy",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_553 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}

// 7. 695 B (server.dll:0x09fb90) — returns CEntityClass*, 2-level inline named -> named base
CEntityClass* GetEntityClass_695() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_695;
    if (!pCached) {
        static CEntClassInfoInitT<CBaseNamed<1>> s_info(
            "point_clientui_world_text_panel", "CPointClientUIWorldTextPanel", "CPointClientUIWorldTextPanel",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_695 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}

// 8. 688 B A (server.dll:0x0b4b70) — returns CEntityClass*, 2-level inline named -> null-designer base
CEntityClass* GetEntityClass_688_NamedToNull() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_688a;
    if (!pCached) {
        static CEntClassInfoInitT<CBaseNullDesigner<2>> s_info(
            "dac_gamerules", "CDACGameRulesProxy", "CDACGameRulesProxy",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_688a = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}

// 9. 688 B B (client.dll:0x2fd6b0) — returns CEntityClass*, 2-level inline null-designer -> named base
CEntityClass* GetEntityClass_688_NullToNamed() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_688b;
    if (!pCached) {
        static CEntClassInfoInitT<CBaseNamed<5>> s_info(
            nullptr, "C_ButtonTimed", "C_ButtonTimed",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_688b = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}

// 10. 702 B (server.dll:0x3bf410) — returns CEntityClass*, 2-level inline named -> base with distinct description
CEntityClass* GetEntityClass_702() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_702;
    if (!pCached) {
        static CEntClassInfoInitT<CBaseWithDesc<3>> s_info(
            "env_tonemap_controller2", "CTonemapController2Alias_env_tonemap_controller2", "CTonemapController2Alias_env_tonemap_controller2",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_702 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}

// 11. 681 B (server.dll:0x9da8f0) — returns CEntityClass*, 2-level inline null-designer -> null-designer base
CEntityClass* GetEntityClass_681() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_681;
    if (!pCached) {
        static CEntClassInfoInitT<CBaseNullDesigner<4>> s_info(
            nullptr, "CBaseAttributableItem", "CBaseAttributableItem",
            &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_681 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_ScriptPair.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pNetworkClass = nullptr;
        return &s_class;
    }
    return pCached;
}
