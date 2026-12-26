// src: RTTI (.?AVCBaseEntity@@, .?AVCBaseModelEntity@@, .?AVCTeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via frozen server_entities.h read-only).
// Reconstructed Source 2 server entity exact-refs networked field setters (10 rows / 669 B, 0 relocs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_entity_exact_ops.h"

// server.dll:0x0a2160 (66 B, exact-refs)
void CBaseEntity::SetEffects(int nEffects) {
    if (m_fEffects != static_cast<uint32_t>(nEffects)) {
        NetworkStateChanged(offsetof(CBaseEntity, m_fEffects), -1, ChangeAccessorFieldPathIndex_t());
        m_fEffects = static_cast<uint32_t>(nEffects);
    }
}

// server.dll:0x0a2440 (67 B, exact-refs)
void CBaseEntityFieldOps::SetTeamNum(int nTeam) {
    if (m_iTeamNum != static_cast<uint8_t>(nTeam)) {
        NetworkStateChanged(offsetof(CBaseEntity, m_iTeamNum), -1, ChangeAccessorFieldPathIndex_t());
        m_iTeamNum = static_cast<uint8_t>(nTeam);
    }
}

// server.dll:0x435370 (67 B, exact-refs)
void CBaseModelEntityFieldOps::SetRenderMode(int nMode) {
    if (m_nRenderMode != static_cast<int8_t>(nMode)) {
        NetworkStateChanged(offsetof(CBaseModelEntity, m_nRenderMode), -1, ChangeAccessorFieldPathIndex_t());
        m_nRenderMode = static_cast<int8_t>(nMode);
    }
}

// server.dll:0x435450 (67 B, exact-refs)
void CBaseModelEntityFieldOps::SetRenderAlpha(int nAlpha) {
    if (m_clrRender[3] != static_cast<uint8_t>(nAlpha)) {
        NetworkStateChanged(offsetof(CBaseModelEntity, m_clrRender), -1, ChangeAccessorFieldPathIndex_t());
        m_clrRender[3] = static_cast<uint8_t>(nAlpha);
    }
}

// server.dll:0x7e0610 (66 B, exact-refs)
void CBaseEntity::SetHealth(int nHealth) {
    if (m_iHealth != nHealth) {
        NetworkStateChanged(offsetof(CBaseEntity, m_iHealth), -1, ChangeAccessorFieldPathIndex_t());
        m_iHealth = nHealth;
    }
}

// server.dll:0x7e0680 (66 B, exact-refs)
void CBaseEntityFieldOps::SetMaxHealth(int nHealth) {
    m_iMaxHealth = nHealth;
}

// server.dll:0x96b710 (66 B, exact-refs)
void CTeamFieldOps::SetRoundsWon(int32_t nRounds) {
    if (m_iRoundsWon != nRounds) {
        NetworkStateChanged(offsetof(CTeam, m_iRoundsWon), -1, ChangeAccessorFieldPathIndex_t());
        m_iRoundsWon = nRounds;
    }
}

// server.dll:0x96b760 (69 B, exact-refs)
void CTeamFieldOps::IncrementRoundsWon() {
    int32_t nNext = m_iRoundsWon + 1;
    if (m_iRoundsWon != nNext) {
        NetworkStateChanged(offsetof(CTeam, m_iRoundsWon), -1, ChangeAccessorFieldPathIndex_t());
        m_iRoundsWon = nNext;
    }
}

// server.dll:0x96c1e0 (69 B, exact-refs)
void CTeamFieldOps::AddScore(int32_t nPoints) {
    m_iScore = m_iScore + nPoints;
}

// server.dll:0x96c230 (66 B, exact-refs)
void CTeamFieldOps::SetScore(int32_t nScore) {
    m_iScore = nScore;
}
