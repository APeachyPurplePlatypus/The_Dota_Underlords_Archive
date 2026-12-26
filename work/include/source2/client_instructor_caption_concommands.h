#pragma once
// src: str ("GAME INSTRUCTOR: ", "Reset all lesson display and success counts.\n",
//           "Open lessons...\n", "\t%s\n", "Run lessons (Displayed / Success)...\n",
//           "\t%s %d/%d \n" in client.dll)
//      imp (tier0.dll!?ConColorMsg@@YAXAEBVColor@@PEBDZZ)
//      disasm client.dll:0x7fafb0, 0x7fb040, 0x7fb140
// Canonical Source 2 GameInstructor ConCommand declarations
// (reads concommand_base.h 100% read-only; 0 ODR collisions).

#include <stddef.h>
#include <stdint.h>

#include "source2/concommand_base.h"
#include "source2/tier1/utlvector.h"

class Color;
__declspec(dllimport) void ConColorMsg(const Color& clr, const char* pMsgFormat, ...);

// GameInstructor ConVar int reader (inherits frozen ConCommandBase + IConVarData; m_nValue at +0x58)
class CInstructorConVarInt : public ConCommandBase, public IConVarData {
public:
    ConVar* m_pParent;            // +0x38
    const char* m_pszDefaultVal;  // +0x40
    char* m_pszString;            // +0x48
    int32_t m_nStringLength;      // +0x50
    float m_flValue;              // +0x54
    int32_t m_nValue;             // +0x58
};
static_assert(offsetof(CInstructorConVarInt, m_nValue) == 0x58, "CInstructorConVarInt::m_nValue");

// Source 2 CBaseLesson / CScriptedIconLesson layout (client.dll:0x7fafb0, 0x7fb040, 0x7fb140)
class CInstructorLessonMeta {
public:
    virtual ~CInstructorLessonMeta(); // vtable at +0x00
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Stop(); // slot 4 (+0x20) public SDK name; client.dll:0x7fa977
    virtual void v5(); virtual void v6();
    virtual void Update(); // slot 7 (+0x38) public SDK name; client.dll:0x7fa991
    void* m_pInstructorOwner;         // +0x08
    CInstructorLessonMeta* m_pRoot;   // +0x10
    void* m_pLessonName;              // +0x18
    void* m_pLessonGroup;             // +0x20
    void* m_pPreReqName;              // +0x28
    void* m_pReplaceKey;              // +0x30
    void* m_pReplaceOnlyWhen;         // +0x38
    uint64_t m_nLessonTiming;         // +0x40
    uint16_t m_nGroupSymbol;          // +0x48
    uint16_t m_nNameSymbol;           // +0x4a
    uint8_t m_nFlags;                 // +0x4c (bit 1 cleared on reset)
    bool m_bStartDisabled;            // +0x4d
    bool m_bNoIconTarget;             // +0x4e
    bool m_bAllowNodrawTarget;        // +0x4f
    int32_t m_nInstanceType;          // +0x50
    int32_t m_nPriority;              // +0x54
    int32_t m_nFixedInstancesMax;     // +0x58
    float m_flStartTime;              // +0x5c
    float m_flInitDelay;              // +0x60
    float m_flLockDuration;           // +0x64
    float m_flSuccessTime;            // +0x68
    int32_t m_nDisplayLimit;          // +0x6c
    int32_t m_nDisplayCount;          // +0x70
    int32_t m_nSuccessAlign;          // +0x74
    int32_t m_nSuccessLimit;          // +0x78
    int32_t m_nSuccessCount;          // +0x7c
};
static_assert(offsetof(CInstructorLessonMeta, m_pRoot) == 0x10, "m_pRoot");
static_assert(offsetof(CInstructorLessonMeta, m_nNameSymbol) == 0x4a, "m_nNameSymbol");
static_assert(offsetof(CInstructorLessonMeta, m_nFlags) == 0x4c, "m_nFlags");
static_assert(offsetof(CInstructorLessonMeta, m_nDisplayLimit) == 0x6c, "m_nDisplayLimit");
static_assert(offsetof(CInstructorLessonMeta, m_nDisplayCount) == 0x70, "m_nDisplayCount");
static_assert(offsetof(CInstructorLessonMeta, m_nSuccessLimit) == 0x78, "m_nSuccessLimit");
static_assert(offsetof(CInstructorLessonMeta, m_nSuccessCount) == 0x7c, "m_nSuccessCount");
static_assert(sizeof(CInstructorLessonMeta) == 0x80, "CInstructorLessonMeta size");

class CInstructorOpenLesson : public CInstructorLessonMeta {
public:
    float m_flDisplayTime;            // +0x80
    float m_flOpenTime;               // +0x84
    float m_flExpireTime;             // +0x88
    float m_flUpdateTime;             // +0x8c
    float m_flTimeout;                // +0x90
    uint32_t m_unk94[2];              // +0x94
    bool m_bHasPlayedSound;           // +0x9c public SDK name; cleared at client.dll:0x7fa984
};
static_assert(offsetof(CInstructorOpenLesson, m_flDisplayTime) == 0x80, "m_flDisplayTime");
static_assert(offsetof(CInstructorOpenLesson, m_flTimeout) == 0x90, "m_flTimeout");

struct CInstructorLessonSymbol {
    uint16_t m_Id;
};
struct CInstructorSymbolTable;
extern const char* LookupInstructorLessonName(CInstructorSymbolTable* pTable, const CInstructorLessonSymbol& sym); // src: client.dll:0xc0a720

extern CInstructorConVarInt* g_pConVarGameInstructorVerbose;           // src: client.dll:0x1167738
extern const Color g_clrInstructorTag;                                 // src: client.dll:0x10b9378
extern const Color g_clrInstructorText;                                // src: client.dll:0x10b937c
extern uint32_t g_nClrInstructorOpenActive;                            // src: client.dll:0x10b9380
extern uint32_t g_nClrInstructorOpenBlocked;                           // src: client.dll:0x10b9384
extern uint32_t g_nClrInstructorOpenReady;                             // src: client.dll:0x10b9388
extern CUtlVector<CInstructorLessonMeta*> g_InstructorLessons;         // src: client.dll:0x10b95d0
extern CUtlVector<CInstructorOpenLesson*> g_InstructorOpenLessons;     // src: client.dll:0x10b95e8
extern int32_t g_nInstructorMinPriority;                     // src: client.dll:0x10b9624
extern bool g_bInstructorDirty;                              // src: client.dll:0x10b96b9
extern bool g_bInstructorDisabled;                           // src: client.dll:0x118e820
extern CInstructorSymbolTable g_InstructorSymbolTable;       // src: client.dll:0x1165e90

// 3 GameInstructor ConCommand callbacks (Source 2 FnCommandCallback_t)
struct CCommandContext;
class CCommand;
void ConCmd_gameinstructor_reset_counts(const CCommandContext& ctx, const CCommand& args);      // src: client.dll:0x7fafb0
void ConCmd_gameinstructor_dump_open_lessons(const CCommandContext& ctx, const CCommand& args); // src: client.dll:0x7fb040
void ConCmd_gameinstructor_dump_run_lessons(const CCommandContext& ctx, const CCommand& args);  // src: client.dll:0x7fb140
