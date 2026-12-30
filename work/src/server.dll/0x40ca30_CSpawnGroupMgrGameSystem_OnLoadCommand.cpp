// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (bound by 0x407990 to "spawn_group_load");
//      str "Usage:  %s <groupname>\n", "mapload", " ". Area game.
#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/client_command_args.h"
#include "source2/client_fake_spawn_group.h"
#include "source2/game_vector_element_types.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/mathlib_vecmat.h"
#include "source2/server_spawngroup_mgr.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);                             // src: imp:tier0.dll!Msg
extern "C" __declspec(dllimport) double V_atof(const char* pStr);                             // src: imp:tier0.dll!V_atof
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);      // src: imp:tier0.dll!V_stristr_fast
__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator,
                                         CUtlVector<char*, CUtlMemory<char*, int>>& outStrings); // src: imp:vstdlib.dll!V_SplitString

extern const matrix3x4a_t g_matIdentity; // src: server.dll:0x1134bb0; guess: name

// server.dll:0x40ca30 (826 B, 7 chunks)
void CSpawnGroupMgrGameSystem::OnLoadCommand(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() >= 2) {
        CSpawnGroupDesc desc;
        desc.m_pszName48 = "mapload";
        desc.m_flField80 = 30.0f;
        *reinterpret_cast<matrix3x4a_t*>(&desc.m_Transform) = g_matIdentity;
        desc.m_bFlag90 = true;

        if (V_stristr_fast(args.ArgS(), " ")) {
            CUtlVector<char*> parts;
            V_SplitString(args.ArgS(), " ", parts);

            int nCount = parts.Count();
            int nArg = 1;
            Vector vecOrigin(0.0f, 0.0f, 0.0f);
            QAngle angAngles(0.0f, 0.0f, 0.0f);

            if (nCount == 2 || nCount == 5 || nCount == 8) {
                desc.m_pszName48 = parts[1];
                nArg = 2;
            }
            if (nCount == 4 || nCount == 5 || nCount == 7 || nCount == 8) {
                for (int i = 0; i < 3; ++i) {
                    vecOrigin[i] = static_cast<float>(V_atof(parts[nArg + i]));
                }
                nArg += 3;
            }
            if (nCount == 7 || nCount == 8) {
                for (int i = 0; i < 3; ++i) {
                    angAngles[i] = static_cast<float>(V_atof(parts[nArg + i]));
                }
            }

            AngleMatrix(angAngles, vecOrigin, *reinterpret_cast<matrix3x4_t*>(&desc.m_Transform));
            desc.m_pszName30 = parts[0];
            engine->LoadSpawnGroup(&desc);

            for (int i = 0; i < parts.Count(); ++i) {
                g_pMemAlloc->Free(parts[i]);
            }
        } else {
            desc.m_pszName30 = args.ArgS();
            engine->LoadSpawnGroup(&desc);
        }
    } else {
        Msg("Usage:  %s <groupname>\n", args[0]);
    }
}
