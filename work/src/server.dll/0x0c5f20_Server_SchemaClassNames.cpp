// src: schema (work/schemas/server.dll.json: IDACPlayerBot, CDAC_Talent, CDACGameMode,
//              CDACPlayerHealth, CDACPlayerWinsLosses, CDACPlayerItemSlots, CDACPlayerLevel);
//      imp (tier0.dll!_V_strncpy);
//      reads schemalib_p20.h read-only (canonical CSchemaClassInfo).
// Reconstructed Source 2 server polymorphic schema class-name formatter callbacks (7 functions, 567 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "source2/server_schema_class_names.h"

using ServerSchemaClassNameDetail::GetSchemaBaseBinding;
using ServerSchemaClassNameDetail::ResolveSchemaDerivedBinding;

namespace {

static inline bool FormatPolymorphicSchemaClassName(void* pToken, const void* pObj, char* pszOut) {
    CSchemaClassInfo* pBase = GetSchemaBaseBinding(pToken);
    CSchemaClassInfo* pDerived = ResolveSchemaDerivedBinding(pBase, pObj);
    uint32_t nFlags = static_cast<uint32_t>(pDerived->m_nClassFlags);
    bool bMissing = ((nFlags >> 7) & 1u) == 0;
    if (!bMissing) {
        _V_strncpy(pszOut, pDerived->m_pszName, 256);
    }
    return true;
}

} // namespace

// server.dll:0x0c5f20 (81 B)
bool FormatSchemaClassName_IDACPlayerBot(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_IDACPlayerBot, pObj, pszOut);
}

// server.dll:0x0c68a0 (81 B)
bool FormatSchemaClassName_CDAC_Talent(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_CDAC_Talent, pObj, pszOut);
}

// server.dll:0x1fcf40 (81 B)
bool FormatSchemaClassName_CDACGameMode(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_CDACGameMode, pObj, pszOut);
}

// server.dll:0x1fcfa0 (81 B)
bool FormatSchemaClassName_CDACPlayerHealth(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_CDACPlayerHealth, pObj, pszOut);
}

// server.dll:0x1fd000 (81 B)
bool FormatSchemaClassName_CDACPlayerWinsLosses(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_CDACPlayerWinsLosses, pObj, pszOut);
}

// server.dll:0x1fd060 (81 B)
bool FormatSchemaClassName_CDACPlayerItemSlots(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_CDACPlayerItemSlots, pObj, pszOut);
}

// server.dll:0x1fd0c0 (81 B)
bool FormatSchemaClassName_CDACPlayerLevel(const void* pObj, char* pszOut, int nUnused, ...) {
    (void)nUnused;
    return FormatPolymorphicSchemaClassName(&ServerSchemaClassNameDetail::g_SchemaToken_CDACPlayerLevel, pObj, pszOut);
}
