#pragma once
// src: RTTI (.?AVCFuncBrush@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncBrush 0x658 [6 fields], base CBaseModelEntity);
//      str ("angles: %g %g %g");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CFuncBrush header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

// ---- CFuncBrush (schema server.dll.json: sizeof 0x658, 6 fields, base CBaseModelEntity) ----
class CFuncBrush : public CBaseModelEntity {
public:
    // src: schema class ops server.dll:0x896ba0 / 0x896960 (inline base constructor)
    CFuncBrush() { m_bScriptedMovement = false; }
    bool CreateVPhysics() override;                                                  // server.dll:0x7f84e0 (73 B)
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags);  // server.dll:0x893690 (230 B)
    void InputToggle(inputdata_t& inputdata);                               // server.dll:0x893780

    // src: Source SDK 2013 game/server/modelentities.h names; the data description (0x892bf0) binds InputTurnOn /
    //      InputTurnOff to 0x8937d0 / 0x8937c0, which jump to slots 216 / 215.
    virtual void TurnOff(); // slot 215 (+0x6b8): server.dll:0x893870
    virtual void TurnOn();  // slot 216 (+0x6c0): server.dll:0x8939a0
    virtual bool IsOn();    // slot 217 (+0x6c8): server.dll:0x893ad0 (no EF_NODRAW)

    int32_t m_iSolidity;        // +0x638
    int32_t m_iDisabled;        // +0x63c
    bool m_bSolidBsp;           // +0x640
    CUtlSymbolLarge m_iszExcludedClass = { nullptr }; // +0x648
    bool m_bInvertExclusion;    // +0x650
    bool m_bScriptedMovement;   // +0x651
};
static_assert(offsetof(CFuncBrush, m_iSolidity) == 0x638, "CFuncBrush::m_iSolidity");
static_assert(offsetof(CFuncBrush, m_iDisabled) == 0x63c, "CFuncBrush::m_iDisabled");
static_assert(offsetof(CFuncBrush, m_bSolidBsp) == 0x640, "CFuncBrush::m_bSolidBsp");
static_assert(offsetof(CFuncBrush, m_iszExcludedClass) == 0x648, "CFuncBrush::m_iszExcludedClass");
static_assert(offsetof(CFuncBrush, m_bInvertExclusion) == 0x650, "CFuncBrush::m_bInvertExclusion");
static_assert(offsetof(CFuncBrush, m_bScriptedMovement) == 0x651, "CFuncBrush::m_bScriptedMovement");
static_assert(sizeof(CFuncBrush) == 0x658, "CFuncBrush size");
