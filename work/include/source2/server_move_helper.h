#pragma once
// src: RTTI (.?AVCMoveHelperServer@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_vsnprintf);
//      reads server_entities.h read-only.
// Standalone Source 2 server CMoveHelperServer header.

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list params);

class IMoveHelperEngine {
public:
    virtual void Me0(); virtual void Me1(); virtual void Me2(); virtual void Me3();
    virtual void Me4(); virtual void Me5(); virtual void Me6(); virtual void Me7();
    virtual void Me8(); virtual void Me9(); virtual void Me10(); virtual void Me11();
    virtual void Me12(); virtual void Me13(); virtual void Me14(); virtual void Me15();
    virtual void Me16(); virtual void Me17(); virtual void Me18(); virtual void Me19();
    virtual void Me20(); virtual void Me21(); virtual void Me22(); virtual void Me23();
    virtual void Me24(); virtual void Me25(); virtual void Me26(); virtual void Me27();
    virtual void Me28(); virtual void Me29(); virtual void Me30(); virtual void Me31();
    virtual void Me32(); virtual void Me33(); virtual void Me34(); virtual void Me35();
    virtual void Me36(); virtual void Me37(); virtual void Me38(); virtual void Me39();
    virtual void Con_NPrintf(int32_t nIdx, const char* pszText); // slot 40 (+0x140)
};

extern IMoveHelperEngine* g_pMoveHelperEngine; // src: server.dll:0x12b5fb8

class CMoveHelperServer {
public:
    virtual void Mh0();

    virtual void Mh1(); virtual void Mh2(); virtual void Mh3(); virtual void Mh4();
    virtual void Mh5(); virtual void Mh6(); virtual void Mh7(); virtual bool PlayerFallingDamage(); /* slot 8 (+0x40), server.dll:0x897740; public Source SDK imovehelper.h */
    virtual void PlayerSetAnimation(int animation); // slot 9 (+0x48), server.dll:0x897930

    void Con_NPrintf(int32_t nIdx, const char* pszFmt, ...); // server.dll:0x8976f0 (80 B)

    CBaseEntity* m_pHostPlayer; // +0x08
};
static_assert(offsetof(CMoveHelperServer, m_pHostPlayer) == 0x08, "CMoveHelperServer::m_pHostPlayer");
