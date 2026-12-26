#pragma once
// src: RTTI (.?AVCDAC_UI_MatchOverScreen@@, .?AV?$CConCommandMemberAccessor@VCDAC_UI_MatchOverScreen@@@@,
//            .?AVConCommand@@, .?AVICommandCallback@@, .?AVICommandCompletionCallback@@,
//            .?AVCPanel2D@panorama@@ in client.dll:0x1863b0)
// Canonical Source 2 CDAC_UI_MatchOverScreen header (reads panorama_panel2d.h & concommand_base.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"
#include "concommand_base.h"

class CDacMatchOverPanelBase : public panorama::CPanel2D {
public:
    virtual ~CDacMatchOverPanelBase(); // src: client.dll:0xaf5df0
};
static_assert(sizeof(CDacMatchOverPanelBase) == 0x20, "CDacMatchOverPanelBase size");

extern void ConCommand_Unregister(ConCommand* pCmd); // src: client.dll:0xbfadb0

class ICommandCallback {
public:
    virtual void CommandCallback(const CCommandContext& context, const CCommand& command) = 0;
};
static_assert(sizeof(ICommandCallback) == 0x08, "ICommandCallback size");

class ICommandCompletionCallback {
public:
    virtual int32_t CommandCompletionCallback(const char* pszPartial, CUtlVector<CUtlString>& commands) = 0;
};
static_assert(sizeof(ICommandCompletionCallback) == 0x08, "ICommandCompletionCallback size");

template <class T>
class CConCommandMemberAccessor
    : public ConCommand
    , public ICommandCallback
    , public ICommandCompletionCallback {
public:
    uint8_t m_Opaque70[0x18]; // +0x70..+0x88 // RULE-EXCEPTION: filler-member, opaque ConCommandMemberAccessor member pointer tail (sizeof 0x88)

    void CommandCallback(const CCommandContext&, const CCommand&) override {}
    int32_t CommandCompletionCallback(const char*, CUtlVector<CUtlString>&) override { return 0; }

    ~CConCommandMemberAccessor() override {
        ConCommand_Unregister(this);
    }
};
static_assert(sizeof(CConCommandMemberAccessor<class CDAC_UI_MatchOverScreen>) == 0x88, "CConCommandMemberAccessor size");

class CDAC_UI_MatchOverScreen : public CDacMatchOverPanelBase {
public:
    CConCommandMemberAccessor<CDAC_UI_MatchOverScreen> m_CmdAccessor; // +0x20..+0xa8

    ~CDAC_UI_MatchOverScreen() override; // src: client.dll:0x1863b0
    void ShowCommand(const CCommandContext& context, const CCommand& args); // src: client.dll:0x186440, console command "dac_show_match_over_screen"
};
static_assert(offsetof(CDAC_UI_MatchOverScreen, m_CmdAccessor) == 0x20, "CDAC_UI_MatchOverScreen::m_CmdAccessor");
static_assert(sizeof(CDAC_UI_MatchOverScreen) == 0xa8, "CDAC_UI_MatchOverScreen size");
