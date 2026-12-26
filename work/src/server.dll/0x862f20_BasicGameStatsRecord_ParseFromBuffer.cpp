// game/server/gamestats.cpp
// src: public Source SDK 2013 BasicGameStatsRecord_t::ParseFromBuffer; called by the statistics file loader
//      (server.dll:0x863720 part, calls at 0x8637bb and 0x86393d)
#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/server_gamestats.h"

// src: public SDK gamestats.h names; the values are those of the version tests at server.dll:0x862fe1, 0x86301e, 0x86305d
#define GAMESTATS_FILE_VERSION_OLD 1
#define GAMESTATS_FILE_VERSION_OLD2 2
#define GAMESTATS_FILE_VERSION_OLD5 5

#define MAX_PLAUSIBLE_COUNT 100000 // guess: name

// server.dll:0x862f20
bool BasicGameStatsRecord_t::ParseFromBuffer(CUtlBuffer& LoadBuffer, int iBufferStatsVersion) {
    bool bRet = true;
    m_nCount = LoadBuffer.GetInt();
    if (m_nCount < 0 || m_nCount > MAX_PLAUSIBLE_COUNT)
        bRet = false;

    // Note, don't put the buckets negative
    int nSeconds = LoadBuffer.GetInt();
    if (nSeconds <= 0)
        nSeconds = 0;
    m_nSeconds = nSeconds;

    m_nCommentary = LoadBuffer.GetInt();
    if (m_nCommentary < 0 || m_nCommentary > MAX_PLAUSIBLE_COUNT)
        bRet = false;

    m_nHDR = LoadBuffer.GetInt();
    if (m_nHDR < 0 || m_nHDR > MAX_PLAUSIBLE_COUNT)
        bRet = false;

    m_nCaptions = LoadBuffer.GetInt();
    if (m_nCaptions < 0 || m_nCaptions > MAX_PLAUSIBLE_COUNT)
        bRet = false;

    for (int i = 0; i < 3; ++i) {
        m_nSkill[i] = LoadBuffer.GetInt();
        if (m_nSkill[i] < 0 || m_nSkill[i] > MAX_PLAUSIBLE_COUNT)
            bRet = false;
    }

    if (iBufferStatsVersion > GAMESTATS_FILE_VERSION_OLD)
        m_bSteam = LoadBuffer.GetChar() ? true : false;

    if (iBufferStatsVersion > GAMESTATS_FILE_VERSION_OLD2)
        m_bCyberCafe = LoadBuffer.GetChar() ? true : false;

    if (iBufferStatsVersion > GAMESTATS_FILE_VERSION_OLD5)
        m_nDeaths = LoadBuffer.GetInt();

    return bRet;
}
