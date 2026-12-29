#pragma once
// src: disasm server.dll:0xa18100 (NavMergeMeshCompletion, 592 B, 3 chunks; str "nav_merge_mesh", "maps/*_selected_*.txt", "MOD", "_selected_", "%s %s"),
//      server.dll:0xa04480 (NavSwitchMeshConCmd, 309 B, 7 chunks; str "Usage: switch_nav filename\n");
//      uses canonical tier1/utlvector.h, tier1/utlstring.h, interfaces/ifilesystem.h, client_command_args.h, server_nav_gamesystem.h, server_spawngroup_mgr.h.
// Standalone Source 2 server nav console command declarations.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_command_args.h"
#include "source2/interfaces/ifilesystem.h"
#include "source2/server_nav_gamesystem.h"
#include "source2/server_spawngroup_mgr.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void _V_FileBase(const char* in, char* out, int maxlen);
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n);
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);

extern IFileSystem* filesystem;           // src: server.dll:0x12b5f90
extern CNavGameSystem* g_pNavGameSystem;  // src: server.dll:0x126e700; guess: name

// src: interfaces/ifilesystem.h (forward declared as 16 B); server.dll:0xa18180..0xa18348
struct FileFindHandle_t {
    IFileSystem* m_pFileSystem; // +0x00
    int64_t m_nHandle;          // +0x08

    FileFindHandle_t() : m_pFileSystem(nullptr), m_nHandle(0) {}
    ~FileFindHandle_t() {
        if (m_pFileSystem) {
            m_pFileSystem->FindClose(this);
        }
        m_pFileSystem = nullptr;
        m_nHandle = 0;
    }
};
static_assert(sizeof(FileFindHandle_t) == 0x10, "FileFindHandle_t size");

void NavMergeMeshCompletion(const char* pszPartial, CUtlVector<CUtlString>& commands); // server.dll:0xa18100 (592 B); guess: name
void NavSwitchMeshConCmd(const CCommandContext& context, const CCommand& args);        // server.dll:0xa04480 (309 B); guess: name
