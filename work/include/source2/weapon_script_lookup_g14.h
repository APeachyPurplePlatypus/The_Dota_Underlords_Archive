#pragma once
// src: RTTI (.?AVCWeaponScriptParser@@ in server.dll & client.dll);
//      disasm server.dll:0x792cf0 / client.dll:0x7a0020 (164 B x2, FindWeaponScript, exact-refs);
//      reads frozen source2/gameeventmanager.h read-only.
// Canonical Source 2 CWeaponScriptParser lookup helper header (0 ODR, 0 shadow structs, 0 filler).

#include <stddef.h>
#include <stdint.h>

#include "source2/gameeventmanager.h"

class CWeaponScriptParserLookup {
public:
    virtual ~CWeaponScriptParserLookup();
    void* m_pScriptScope;                                 // +0x08
    CUtlEventMap<const char*, void*, int32_t> m_ScriptMap; // +0x10..+0x40

    void* FindWeaponScript(const char* pszName); // src: server.dll:0x792cf0, client.dll:0x7a0020 (164 B x2, exact-refs)
};
static_assert(offsetof(CWeaponScriptParserLookup, m_ScriptMap) == 0x10, "CWeaponScriptParserLookup::m_ScriptMap");
