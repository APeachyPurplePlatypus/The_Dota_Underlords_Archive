// src: RTTI (.?AVCLogicNPCCounter@@, .?AVCLogicNPCCounterAABB@@, .?AVCLogicNPCCounterOBB@@ in server.dll, slot 211);
//      ConVar logic_npc_counter_debug (server.dll:0x1285b50, str "logic_npc_counter_debug");
//      str "Count All: %i", "Factor All: %f", "Count 1: %i", "Factor 1: %f",
//          "Count 2: %i", "Factor 2: %f", "Count 3: %i", "Factor 3: %f";
//      g_pDebugOverlay (server.dll:0x12b6380), vec3_angle (server.dll:0x12557b0).
//      guess: method name DebugDraw (vtable slot 211 across all three counter classes).
#define GAME_DLL
#include "source2/server_logic_npc_counter.h"
#include "source2/interfaces/idebugoverlay.h"

extern ConVar logic_npc_counter_debug; // src: server.dll:0x1285b50
extern QAngle vec3_angle;              // src: server.dll:0x12557b0

// server.dll:0x87be80 (695 B, 3 chunks: 0x87be80, 0x87bed3, 0x87c11d)
void CLogicNPCCounter::DebugDraw(int nCountAll, float flFactorAll, int nCount1, float flFactor1,
                                 int nCount2, float flFactor2, int nCount3, float flFactor3) {
    if (!logic_npc_counter_debug.GetBool())
        return;

    Vector vPos = m_vOrigin;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count All: %i", nCountAll);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor All: %f", flFactorAll);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 1: %i", nCount1);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 1: %f", flFactor1);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 2: %i", nCount2);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 2: %f", flFactor2);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 3: %i", nCount3);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 3: %f", flFactor3);

    g_pDebugOverlay->AddSphereOverlay(m_vOrigin, m_flDistanceMax, 0, 0, 0, 128, 0, 16, 0.2, true, true);
}

// server.dll:0x87c550 (689 B, 3 chunks: 0x87c550, 0x87c5a3, 0x87c7e7)
void CLogicNPCCounterAABB::DebugDraw(int nCountAll, float flFactorAll, int nCount1, float flFactor1,
                                     int nCount2, float flFactor2, int nCount3, float flFactor3) {
    if (!logic_npc_counter_debug.GetBool())
        return;

    Vector vPos = m_vOrigin;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count All: %i", nCountAll);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor All: %f", flFactorAll);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 1: %i", nCount1);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 1: %f", flFactor1);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 2: %i", nCount2);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 2: %f", flFactor2);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 3: %i", nCount3);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 3: %f", flFactor3);

    g_pDebugOverlay->AddBoxOverlayLegacy(m_vOrigin, m_vDistanceOuterMins, m_vDistanceOuterMaxs,
                                         &vec3_angle, 0, 128, 0, 0, 0.2);
}

// server.dll:0x87c940 (690 B, 3 chunks: 0x87c940, 0x87c993, 0x87cbd8)
void CLogicNPCCounterOBB::DebugDraw(int nCountAll, float flFactorAll, int nCount1, float flFactor1,
                                    int nCount2, float flFactor2, int nCount3, float flFactor3) {
    if (!logic_npc_counter_debug.GetBool())
        return;

    Vector vPos = m_vOrigin;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count All: %i", nCountAll);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor All: %f", flFactorAll);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 1: %i", nCount1);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 1: %f", flFactor1);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 2: %i", nCount2);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 2: %f", flFactor2);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Count 3: %i", nCount3);
    vPos.z += 12.0f;
    g_pDebugOverlay->AddTextOverlay(vPos, 0.2, "Factor 3: %f", flFactor3);

    g_pDebugOverlay->AddBoxOverlayLegacy(m_vOrigin, m_vDistanceOuterMins, m_vDistanceOuterMaxs,
                                         &m_angAngles, 0, 128, 0, 0, 0.2);
}
