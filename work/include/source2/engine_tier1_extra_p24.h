#pragma once
// src: imp:tier0.dll!V_sscanf, imp:tier0.dll!g_pMemAlloc, imp:vstdlib.dll!V_CompareNameWithWildcards;
//      str "%g %g %g %g", " MB", " KB";
//      verified against server.dll:0xb337c0, 0xbfa100, 0xb19510, 0xb19600, 0xb4e120,
//                                  0xb316b0, 0xb318c0 &
//                       client.dll:0xa60b20, 0xc1e070, 0xa68610, 0xa68700, 0xa9da70,
//                                  0xa5efc0, 0xa5f1d0.
// Standalone Source 2 paired mathlib/EntityIO/VScript/GCSDK/Tier1 helper header
// (reads frozen entity_common.h, entity2_stack_annotation.h, engine_entityio_p23.h,
//  engine_entity_script_p24.h, mathlib_types.h, tier1_containers.h 100% read-only;
//  zero frozen-header edits, zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_common.h"
#include "source2/entity2_stack_annotation.h"
#include "source2/engine_entityio_p23.h"
#include "source2/engine_entity_script_p24.h"
#include "source2/mathlib_types.h"

extern "C" {
__declspec(dllimport) int V_sscanf(const char* buffer, const char* format, ...); // src: imp:tier0.dll!V_sscanf
__declspec(dllimport) int V_CompareNameWithWildcards(const char* wildcard, const char* string, bool bCaseSensitive); // src: imp:vstdlib.dll!V_CompareNameWithWildcards
}

// ---------------------------------------------------------------------------
// 1. ParseQuaternionOrAngles (server:0xb337c0 / client:0xa60b20; 161 B x2)
// ---------------------------------------------------------------------------
extern const Quaternion g_quatIdentityParse; // src: server.dll:0x1134be0
extern void AngleQuaternionPair(const QAngle& angles, Quaternion& outQuat); // src: server.dll:0xb88b30
bool ParseQuaternionOrAngles(const char* pszText, Quaternion& outQuat); // 161 B x2

// ---------------------------------------------------------------------------
// 3. CEntityInstanceScriptOps: InputRunScriptCode & OnDormantStateChanged
//    (reuses frozen CVariantBase<CVariantDefaultAllocator> from entity2_stack_annotation.h!)
//    (server:0xb19510, 0xb19600 / client:0xa68610, 0xa68700)
// ---------------------------------------------------------------------------
struct CEntityInputPacket {
    void* m_pActivator;                                   // +0x00
    void* m_pCaller;                                      // +0x08
    uint64_t m_nOutputId;                                 // +0x10
    CVariantBase<CVariantDefaultAllocator>* m_pVar;       // +0x18
};
static_assert(offsetof(CEntityInputPacket, m_pVar) == 0x18, "CEntityInputPacket::m_pVar");

extern char g_szScriptInputScratch[512]; // src: server.dll:0x125e370
extern void RunEntityScriptCode(void* pMgr, const char* pszCode, void* pScope, bool bVerbose); // src: server.dll:0xb3da80

extern bool g_bEntityDormancyDirty; // src: server.dll:0x12537f8
extern void MoveEntityIdentityToDormant(CEntitySystem* pSys, CEntityIdentity* pIdent); // src: server.dll:0xb2c9c0
extern void MoveEntityIdentityToActive(CEntitySystem* pSys, CEntityIdentity* pIdent);  // src: server.dll:0xb1e4c0
extern void NotifyClassEntityDormant(void* pClassInfo, CEntityIdentity* pIdent);       // src: server.dll:0xb33a70
extern void NotifyClassEntityActive(void* pClassInfo, CEntityIdentity* pIdent);        // src: server.dll:0xb31680

class CEntityInstanceScriptOps : public CEntityInstance {
public:
    void EnsureScriptComponent(); // src: server.dll:0xb1a6d0
    void InputRunScriptCode(const CEntityInputPacket& inputdata);              // 127 B x2
    void OnDormantStateChanged(int32_t nOldState, int32_t nNewState);          // 122 B x2
};

// ---------------------------------------------------------------------------
// 4. Entity class factory & designer wildcard matching
//    (server:0xb316b0, 0xb318c0 / client:0xa5efc0, 0xa5f1d0)
// ---------------------------------------------------------------------------
struct CEntityLayoutDesc {
    const char* m_pszTypeName; // +0x00
    void* m_pTypeScope;        // +0x08
    void* m_pSchemaClass;      // +0x10
    uint32_t m_nInstanceSize;  // +0x18
};
static_assert(offsetof(CEntityLayoutDesc, m_nInstanceSize) == 0x18, "CEntityLayoutDesc::m_nInstanceSize");

struct CEntityClassMeta {
    const char* m_pszClassName;     // +0x00
    const char* m_pszCppName;       // +0x08
    void* m_pParentClass;           // +0x10
    void* m_pFirstFactory;          // +0x18
    void* m_pBindings;              // +0x20
    CEntityLayoutDesc** m_ppLayout; // +0x28
};
static_assert(offsetof(CEntityClassMeta, m_ppLayout) == 0x28, "CEntityClassMeta::m_ppLayout");

struct CEntityClassFactory {
    void* m_pNextFactory;          // +0x00
    const char* m_pszName;         // +0x08
    void* m_pEntitySystem;         // +0x10
    void* m_pScriptDesc;           // +0x18
    uint64_t m_nClassFlags;        // +0x20
    void* m_pAllocHeap;            // +0x28
    CEntityClassMeta* m_pClassMeta;// +0x30

    void* AllocZeroedInstance() const; // 75 B x2 (exact-refs)
};
static_assert(offsetof(CEntityClassFactory, m_pClassMeta) == 0x30, "CEntityClassFactory::m_pClassMeta");

struct CEntityDesignerDesc {
    void* m_pNext;                 // +0x00
    void* m_pPrev;                 // +0x08
    const char* m_pszClassName;    // +0x10
    const char* m_pszCppName;      // +0x18
    void* m_pFactory;              // +0x20
    void* m_pSchemaInfo;           // +0x28
    uint64_t m_nClassId;           // +0x30
    void* m_pScriptDesc;           // +0x38
    const char* m_pszDesignerName; // +0x40

    bool MatchesWildcardName(const char* pszPattern) const; // 47 B x2 (exact-refs)
};
static_assert(offsetof(CEntityDesignerDesc, m_pszDesignerName) == 0x40, "CEntityDesignerDesc::m_pszDesignerName");

// ---------------------------------------------------------------------------
// 5. CUtlString assignment used by SaveKV3TextChecked
// ---------------------------------------------------------------------------
namespace GCSDK {

// Subclass adds operator=(const char*) without modifying read-only tier1_containers.h CUtlString.
class CUtlStringUnit : public CUtlString {
public:
    CUtlStringUnit& operator=(const char* pszValue); // src: server.dll:0xbdc7b0
};
static_assert(sizeof(CUtlStringUnit) == sizeof(CUtlString), "CUtlStringUnit size");

} // namespace GCSDK
