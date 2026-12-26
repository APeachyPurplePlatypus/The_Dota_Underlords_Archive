#pragma once
// src: str (shipped entity designer/class/base/description strings across 620 server.dll + 98 client.dll
//           CEntityClass static registration initializers & getters, 553..702 B = 460,157 B);
//      disasm server.dll:0x0019d0 (587 B), 0x09fe60 (695 B), 0x3cc330 (688 B), client.dll:0x001cb0 (587 B).
// Canonical Source 2 CEntityClass / EntClassInfo_t static registration header.

#include <stddef.h>
#include <stdint.h>
#include <emmintrin.h>

#include "tier1/utlvector.h"
#include "tier1_containers.h" // CEntityHandle
#include "variant.h" // CVariant

struct datamap_t;
struct ScriptClassDesc_t;
struct CSchemaClassBinding;
class CEntityClass;
class CEntityIdentity;
class CEntityInstance;
class CEntityComponentHelper;

// public Source 2 SDK entity2/entityclass.h. One entry of the null-terminated table a class with a component of its
// own hands to its CEntityClass (+0x28): CEntitySystem walks it in 16-byte steps until the first pointer is null and
// compares the first name (server.dll:0xb2d73d..0xb2d826, 0xb24164..0xb24227).
struct EntClassComponentOverride_t {
    const char* pszBaseComponent;
    const char* pszOverrideComponent;
};

namespace EntityClassInit {

struct EntInput_t;  // entity_class_inputs.h
struct EntOutput_t; // entity_class_inputs.h

extern CEntityClass* g_pEntityClassList;

struct EntClassInfo_t {
    const char* m_pszDesignerName;    // +0x00
    const char* m_pszClassName;       // +0x08
    const char* m_pszDescription;     // +0x10
    CEntityClass* m_pEntityClass;     // +0x18
    EntClassInfo_t* m_pBaseClassInfo; // +0x20
    // +0x28 is the class's static schema binding, +0x30 its data description map (ec2, 2026-11-29; the two members
    // were typed and named as two datamaps before). Evidence: the object at +0x28 has the layout of the value-class
    // bindings the schema class-ops rows reference as SchemaClassBindingStorage<T>::s_Binding (name +0x08, size +0x18,
    // field table +0x28: server.dll .data 0x11381a0 "CPointClientUIWorldPanel" beside 0x1174a20
    // "constraint_axislimit_t"); the object at +0x30 is the one the recorded data-description rows bind as
    // <class>::m_DataMap (183 of 183 classes that have such a row: same address, same class name; e.g.
    // server.dll 0x1139580 = CPointClientUIWorldPanel::m_DataMap of server.dll:0x09d730). Order and names follow the
    // public Source 2 SDK EntClassInfo_t (m_pSchemaBinding, m_pDataDescMap).
    CSchemaClassBinding* m_pSchemaBinding; // +0x28
    datamap_t* m_pDataDescMap;             // +0x30
};
static_assert(sizeof(EntClassInfo_t) == 0x38, "EntClassInfo_t size mismatch");

template <typename BaseClass>
struct CEntClassInfoInitT : EntClassInfo_t {
    CEntClassInfoInitT(
        const char* pszDesignerName,
        const char* pszClassName,
        const char* pszDescription,
        CSchemaClassBinding* pSchemaBinding,
        datamap_t* pDataMap) {
        m_pszDesignerName = pszDesignerName;
        m_pszClassName = pszClassName;
        m_pszDescription = pszDescription;
        m_pEntityClass = nullptr;
        m_pBaseClassInfo = BaseClass::GetEntityClassInfo();
        m_pSchemaBinding = pSchemaBinding;
        m_pDataDescMap = pDataMap;
    }
    // Legacy spelling: sources written before the +0x28 member was typed declare the schema binding of a class as a
    // second datamap_t (`g_<class>_DataMap`, with the data description map as `g_<class>_PredMap`) and pass both as
    // datamaps. Same stores; new sources use the constructor above.
    CEntClassInfoInitT(
        const char* pszDesignerName,
        const char* pszClassName,
        const char* pszDescription,
        datamap_t* pSchemaBindingAsDataMap,
        datamap_t* pDataMap) {
        m_pszDesignerName = pszDesignerName;
        m_pszClassName = pszClassName;
        m_pszDescription = pszDescription;
        m_pEntityClass = nullptr;
        m_pBaseClassInfo = BaseClass::GetEntityClassInfo();
        m_pSchemaBinding = reinterpret_cast<CSchemaClassBinding*>(pSchemaBindingAsDataMap);
        m_pDataDescMap = pDataMap;
    }
};

template <typename T>
struct CEntityClassVec {
    CEntityClassVec() {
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
static_assert(sizeof(CEntityClassVec<uint16_t>) == 0x18, "CEntityClassVec size mismatch");

struct EntityClassSubPair_t {
    EntityClassSubPair_t() : m_pFirst(nullptr), m_pSecond(nullptr) {}
    void* m_pFirst;
    void* m_pSecond;
};

struct EntityClassSubTableCounts_t {
    int32_t m_nUnreferenced00; // guess: use not known
    uint16_t m_nOutputCount;   // +0x04 server.dll:0xb31740 (movzx r8d, word ptr [rsi+0xac])
    uint16_t m_nUnreferenced06; // guess: use not known
};
static_assert(sizeof(EntityClassSubTableCounts_t) == 8, "EntityClassSubTableCounts_t size");

// Aggregate constant matching shipped .rdata 16-byte constant {0, 0, 9, 0} with zero ??__E* dynamic init.
static const __m128i kDefaultSubclassHeader = { { 0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0 } };

} // namespace EntityClassInit

// m_nFlags values used here. src: public Source 2 SDK entity2/entityclass.h
enum {
    FENTCLASS_NON_NETWORKABLE = 1 << 0,
    FENTCLASS_FORCE_EHANDLE = 1 << 3,
    FENTCLASS_INHERITED_BIT4 = 1 << 4,      // guess: name; a derived class takes it over (server.dll:0xb336a0)
    FENTCLASS_SUSPEND_OUTSIDE_PVS = 1 << 5, // server.dll:0xb2ea5e
    FENTCLASS_ANONYMOUS = 1 << 6,
};

// The entity class record: one function-local static per class, built by the class getter.
// The class is the GLOBAL `class CEntityClass` (cl3b, 2026-11-29; it was EntityClassInit::CEntityClass, a struct):
// the recorded tier1 instantiations spell it `PEAVCEntityClass@@` (CUtlMap<const char*, CEntityClass*, unsigned
// short>::NewNode, server.dll:0xb29a40) and the public Source 2 SDK declares it at global scope. Member names follow
// the SDK (entity2/entityclass.h) where this build's layout shows the member; the layout itself (0x110 bytes) is
// this build's: the SDK lists a later, larger one. Members whose line says "other team's name" keep the name the
// header had; nothing in the recorded code shows what they are.
class CEntityClass {
public:
    // SDK nested records. ComponentOffsets_t: BuildComponentRecursive stores 16-bit values through the +0x58
    // pointer (server.dll:0xb20599 `mov [rax+r14*2],bx`); the game code reads one by component slot index
    // (server.dll:0x9229a0). ComponentHelper_t: the { offset, helper } pairs BuildComponentRecursive writes
    // (server.dll:0xb205be..0xb205ce); guess: that the +0x68 vector holds this record (SDK m_AllHelpers).
    struct ComponentOffsets_t {
        uint16_t m_nOffset;
    };
    struct ComponentHelper_t {
        size_t m_nOffset;
        CEntityComponentHelper* m_pComponentHelper;
    };
    // src: public Source 2 SDK; server.dll:0xb312a0, 0xb31490 fill the two lists, 0xb31700 sorts them by name
    struct ClassInputInfo_t {
        CUtlSymbolLarge m_Name;
        EntityClassInit::EntInput_t* m_pInput;
        bool operator==(const ClassInputInfo_t& other) const { return m_Name == other.m_Name; }
    };
    struct ClassOutputInfo_t {
        CUtlSymbolLarge m_Name;
        EntityClassInit::EntOutput_t* m_pOutput;
        bool operator==(const ClassOutputInfo_t& other) const { return m_Name == other.m_Name; }
    };

    CEntityClass()
        : m_designerName()
        , m_nBindingFlags(0)
        , m_ComponentOffsets()
        , m_AllHelpers()
        , m_vSubclassHeader(EntityClassInit::kDefaultSubclassHeader)
        , m_SubTableRange()
        , m_nSubTableKey(0)
        , m_nSubTableCount(0)
        , m_SubTableTail()
        , m_classInputInfos()
        , m_classOutputInfos()
        , m_requiredEHandle() {
        m_pScriptDesc = nullptr;
        m_pInputs = nullptr;
        m_pBaseClassInfo = nullptr;
        m_pClassInfo = nullptr;
        m_nFlags = 0;
        m_pNext = EntityClassInit::g_pEntityClassList;
        EntityClassInit::g_pEntityClassList = this;
        m_nInputCount = 0;
        m_pOutputs = nullptr;
        m_nOutputCount = 0;
        m_pResourceManifest = nullptr;
    }

    ~CEntityClass();

    // guess: name. The handle this class, or the nearest base class that has one, forces on its entity.
    CEntityHandle GetRequiredEHandle() const; // src: server.dll:0xb276c0, client.dll:0xa551a0

    // guess: names. Called when the class is registered: pools the designer name and takes over the inherited flags.
    void InitOnRegister(); // src: server.dll:0xb336a0, client.dll:0xa60a00
    // guess: names of the functions below and of the unused last parameter (always -1)
    void AddInputs(EntityClassInit::EntInput_t* pInputs, int nCount, int nReserved);    // src: server.dll:0xb312a0
    void AddOutputs(EntityClassInit::EntOutput_t* pOutputs, int nCount, int nReserved); // src: server.dll:0xb31490
    int FindInput(const CUtlSymbolLarge& name) const; // binary search in the sorted list
    // Fills both lists from the tables of this class and sorts them by name. guess: name
    void InitInputsAndOutputs(); // src: server.dll:0xb31700
    // The second output table (server.dll:0xb31740)
    EntityClassInit::EntOutput_t* GetSubTableOutputs() const {
        return static_cast<EntityClassInit::EntOutput_t*>(m_SubTableRange.m_pSecond);
    }
    // Calls the input of this class or of the nearest base class that has it; 0 = no such input, 2 = called.
    int AcceptInput(CEntityInstance* pEntity, CUtlSymbolLarge name, CEntityInstance* pCaller, void* pContext,
                    const CVariant* pValue, int nOutputID) const; // src: server.dll:0xb31170
    void InheritFlag(int nFlag) {
        if (m_nFlags & nFlag) {
            return;
        }
        for (const CEntityClass* pBase = GetBaseClass(); pBase; pBase = pBase->GetBaseClass()) {
            if (pBase->m_nFlags & nFlag) {
                m_nFlags |= nFlag;
                return;
            }
        }
    }
    // guess: names. The schema destructor of the class (server.dll:0xb32940), the memory (0xb32cd0) and the list of the
    // identities of the class (0xb33a70)
    void DestructInstance(CEntityInstance* pEntity);
    void FreeInstance(CEntityInstance* pEntity);
    void RemoveEntity(CEntityIdentity* pIdentity);
    bool HasComponents() const { return (m_nBindingFlags & 2) != 0; } // guess: name
    const CEntityClass* GetBaseClass() const { return m_pBaseClassInfo ? m_pBaseClassInfo->m_pEntityClass : nullptr; }

    ScriptClassDesc_t* m_pScriptDesc;                   // +0x00
    EntityClassInit::EntInput_t* m_pInputs;             // +0x08 input table of the class (entity_class_inputs.h)
    int32_t m_nInputCount;                              // +0x10
    EntityClassInit::EntOutput_t* m_pOutputs;           // +0x18 output table (server.dll:0xb31720; null in every shipped getter)
    int32_t m_nOutputCount;                             // +0x20 guess: name
    EntClassComponentOverride_t* m_pComponentOverrides; // +0x28
    EntityClassInit::EntClassInfo_t* m_pClassInfo;      // +0x30
    EntityClassInit::EntClassInfo_t* m_pBaseClassInfo;  // +0x38
    CUtlSymbolLarge m_designerName;                     // +0x40 SDK name; pooled copy of the designer name (server.dll:0xb336a0)
    int32_t m_nFlags;                                   // +0x48 (SDK m_flags)
    int32_t m_nBindingFlags;                            // +0x4c other team's name
    CUtlVector<ComponentOffsets_t> m_ComponentOffsets;  // +0x50..+0x68
    CUtlVector<ComponentHelper_t> m_AllHelpers;         // +0x68..+0x80
    __m128i m_vSubclassHeader;                          // +0x80..+0x90 ({0, 0, 9, 0}) other team's name
    EntityClassInit::EntityClassSubPair_t m_SubTableRange; // +0x90..+0xa0 other team's name
    uint64_t m_nSubTableKey;                            // +0xa0 other team's name
    union {
        int64_t m_nSubTableCount;                       // +0xa8 other team's name; the constructor clears all 8 bytes at once
        EntityClassInit::EntityClassSubTableCounts_t m_SubTableCounts;
    };
    EntityClassInit::EntityClassSubPair_t m_SubTableTail;  // +0xb0..+0xc0 other team's name
    CUtlVector<ClassInputInfo_t> m_classInputInfos;     // +0xc0..+0xd8 SDK name
    CUtlVector<ClassOutputInfo_t> m_classOutputInfos;   // +0xd8..+0xf0 SDK name
    CEntityHandle m_requiredEHandle;                    // +0xf0 SDK name; valid with FENTCLASS_FORCE_EHANDLE (server.dll:0xb276c0)
    CEntityClass* m_pNext;                              // +0xf8
    // Head of the per-class identity list (CEntityIdentity::m_pPrevByClass / m_pNextByClass): server.dll:0xb31680
    // links an identity in front of it.
    CEntityIdentity* m_pFirstEntity;                    // +0x100
    void* m_pResourceManifest;                          // +0x108 other team's name (SDK position: m_pServerClass)
};

static_assert(sizeof(CEntityClass) == 0x110, "CEntityClass size mismatch");
static_assert(offsetof(CEntityClass, m_pComponentOverrides) == 0x28, "m_pComponentOverrides offset");
static_assert(offsetof(CEntityClass, m_pClassInfo) == 0x30, "m_pClassInfo offset");
static_assert(offsetof(CEntityClass, m_ComponentOffsets) == 0x50, "m_ComponentOffsets offset");
static_assert(offsetof(CEntityClass, m_AllHelpers) == 0x68, "m_AllHelpers offset");
static_assert(offsetof(CEntityClass, m_vSubclassHeader) == 0x80, "m_vSubclassHeader offset");
static_assert(offsetof(CEntityClass, m_classInputInfos) == 0xc0, "m_classInputInfos offset");
static_assert(offsetof(CEntityClass, m_classOutputInfos) == 0xd8, "m_classOutputInfos offset");
static_assert(offsetof(CEntityClass, m_requiredEHandle) == 0xf0, "m_requiredEHandle offset");
static_assert(offsetof(CEntityClass, m_pNext) == 0xf8, "m_pNext offset");
static_assert(offsetof(CEntityClass, m_pFirstEntity) == 0x100, "m_pFirstEntity offset");
static_assert(offsetof(CEntityClass, m_pResourceManifest) == 0x108, "m_pResourceManifest offset");

namespace EntityClassInit {

extern EntClassInfo_t* GetExternalBaseClassInfo();
extern ScriptClassDesc_t* GetExternalScriptDesc();
extern datamap_t g_DataMapDerived;
extern datamap_t g_PredMapDerived;
extern datamap_t g_DataMapBase;
extern datamap_t g_PredMapBase;

struct CExternalBase {
    static EntClassInfo_t* GetEntityClassInfo() { return GetExternalBaseClassInfo(); }
};

} // namespace EntityClassInit

// ---- uniform registration form (ec1, 2026-11-29) ----
// One spelling of the per-class registration gives every shipped shape (study: work/cal/lt4/sd/perm.log, shape.log;
// inventory: work/cal/ec1/): the getter has one return and reads the base-class info into a local before the two
// class-info stores; the cache pointer is a namespace-scope variable initialised with the getter. The compiler then
// decides the rest: a getter that is only called by its own initialiser is expanded into it (435..594 B dynamic
// initialisers, e.g. client.dll:0x001cb0), a getter that expands a script-description builder or is called from
// elsewhere stays out of line behind a 21-byte dynamic initialiser (client.dll:0x2ff350 + 0x02a330).
// guess: macro and helper names (the public Source 2 SDK publishes CEntityClass / EntClassInfo_t /
// EntClassComponentOverride_t but not the registration macros); the per-class names <class>_ClassInfo, g_pEntityClass_<class> and
// GetEntityClass_<class> are the ones the recorded link-time groups already use.
// The macros are used inside a namespace that sees EntityClassInit (ClientEntityClassInit / ServerEntityClassInit);
// the ones that name a script description need "source2/vscript/ivscript.h" or the declaration below.

// Per-class script description getter: the declaration of source2/vscript/ivscript.h, repeated so that a registration
// source that takes its classes from the game entity headers can name a description without the vscript header
// (ivscript.h and entity_io.h each declare the field-type enumerators and cannot be seen together).
template <typename T> ScriptClassDesc_t* GetScriptDesc();

namespace EntityClassInit {

// The component override table of a class with a body component of its own (CEntityClass::m_pComponentOverrides):
// { "CBodyComponent", "<component class>" } and the terminating null entry. The shipped getters build it at run time
// behind a guard (four stores, e.g. server.dll:0x435776), which an aggregate table would not need.
// guess: this class and its constructor (the form that gives the guarded stores).
struct CEntClassComponentOverrides {
    CEntClassComponentOverrides(const char* pszBaseComponent, const char* pszOverrideComponent) {
        m_Overrides[0].pszBaseComponent = pszBaseComponent;
        m_Overrides[0].pszOverrideComponent = pszOverrideComponent;
        m_Overrides[1].pszBaseComponent = nullptr;
        m_Overrides[1].pszOverrideComponent = nullptr;
    }
    EntClassComponentOverride_t m_Overrides[2];
};

} // namespace EntityClassInit

// Class info of an entity class: one function-local static per class. A class whose info getter is out of line in
// the shipped module (several derived classes name it as their base) is only declared in the sources that use it.
#define DECLARE_ENTITY_CLASS_INFO(className) \
    struct className##_ClassInfo { \
        static EntClassInfo_t* GetEntityClassInfo(); \
    }

#define IMPLEMENT_ENTITY_CLASS_INFO(className, baseClassName, designerName, description, pSchemaBinding, pDataMap) \
    struct className##_ClassInfo { \
        static EntClassInfo_t* GetEntityClassInfo() { \
            static CEntClassInfoInitT<baseClassName##_ClassInfo> s_info( \
                designerName, #className, description, pSchemaBinding, pDataMap); \
            return &s_info; \
        } \
    }

// Body-component info of a class that registers one ("CBodyComponent" / "<component class>").
#define IMPLEMENT_ENTITY_COMPONENT_INFO(componentClassName, componentName) \
    struct componentClassName##_ComponentInfo { \
        static EntClassComponentOverride_t* GetComponentInfo() { \
            static CEntClassComponentOverrides s_info(componentName, #componentClassName); \
            return s_info.m_Overrides; \
        } \
    }

#define DECLARE_ENTITY_CLASS(className) \
    extern CEntityClass* g_pEntityClass_##className; \
    CEntityClass* GetEntityClass_##className()

// The getter. scriptDescExpr / componentExpr are the values of CEntityClass::m_pScriptDesc / m_pComponentOverrides.
#define _ENTITY_CLASS_GETTER(className, scriptDescExpr, componentExpr) \
    CEntityClass* GetEntityClass_##className() { \
        static CEntityClass s_class; \
        CEntityClass* pClass = g_pEntityClass_##className; \
        if (!pClass) { \
            EntClassInfo_t* pInfo = className##_ClassInfo::GetEntityClassInfo(); \
            pClass = &s_class; \
            g_pEntityClass_##className = pClass; \
            EntClassInfo_t* pBaseInfo = pInfo->m_pBaseClassInfo; \
            s_class.m_pClassInfo = pInfo; \
            s_class.m_pBaseClassInfo = pBaseInfo; \
            pInfo->m_pEntityClass = &s_class; \
            s_class.m_pScriptDesc = scriptDescExpr; \
            s_class.m_pComponentOverrides = componentExpr; \
        } \
        return pClass; \
    }

#define ENTITY_CLASS_GETTER(className, scriptClassName) \
    _ENTITY_CLASS_GETTER(className, GetScriptDesc<scriptClassName>(), nullptr)

#define ENTITY_CLASS_GETTER_COMPONENT(className, scriptClassName, componentClassName) \
    _ENTITY_CLASS_GETTER(className, GetScriptDesc<scriptClassName>(), \
                         componentClassName##_ComponentInfo::GetComponentInfo())

// The cache pointer and its dynamic initialiser (`??__Eg_pEntityClass_<class>`).
#define ENTITY_CLASS_INSTANCE(className) \
    CEntityClass* g_pEntityClass_##className = GetEntityClass_##className()

// The pair as one registration: what a class's own source file holds.
#define IMPLEMENT_ENTITY_CLASS(className, scriptClassName) \
    ENTITY_CLASS_GETTER(className, scriptClassName) \
    ENTITY_CLASS_INSTANCE(className)

#define IMPLEMENT_ENTITY_CLASS_COMPONENT(className, scriptClassName, componentClassName) \
    ENTITY_CLASS_GETTER_COMPONENT(className, scriptClassName, componentClassName) \
    ENTITY_CLASS_INSTANCE(className)
