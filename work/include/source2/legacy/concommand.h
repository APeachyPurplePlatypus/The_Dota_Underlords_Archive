#pragma once
// Source 2 console command registration: ConCommandBase, ConCommand and the CON_COMMAND macros.
// (cc1, 2026-11-30: this is the ConCommandBase / ConCommand text of concommand_base.h moved here unchanged, so that a
// translation unit which sees another header's ConVar can still define console commands; concommand_base.h includes
// this file and adds IConVarData / ConVar.)
// src: RTTI ConCommand (client.dll 0xcef878, server.dll 0xc7b600)
// Only the members whose offsets are visible in the shipped constructors/destructors are named; the rest stay typed unkNN.
#include <stdint.h>
#include <stddef.h>
#include "../tier1/utlvector.h"

class CUtlString;
struct CCommandContext;
struct CCommand;
class ICommandCallback;
class ICommandCompletionCallback;

class ConCommandBase {
public:
    virtual ~ConCommandBase();
    virtual void Unk_01();

    ConCommandBase* m_pNext;     // 0x08 singly linked list of registered commands
    bool m_bRegistered;          // 0x10
    bool m_bUnk11;               // 0x11
    const char* m_pszName;       // 0x18
    const char* m_pszHelpString; // 0x20
    uint64_t m_nFlags;           // 0x28

    ConCommandBase() : m_pNext(nullptr), m_bRegistered(false), m_bUnk11(false), m_pszName(nullptr), m_pszHelpString(nullptr), m_nFlags(0) {}
};
static_assert(sizeof(ConCommandBase) == 0x30, "ConCommandBase size");

typedef void (*FnCommandCallback_t)(const CCommandContext& context, const CCommand& command);
typedef void (*FnCommandCallbackV1_t)(void);
typedef void (*FnCommandCompletionCallback_t)(const char* partial, CUtlVector<CUtlString>& commands);

// One registered command callback (a function pointer plus a small kind field).
struct ConCommandCallbackEntry_t {
    void* m_pfn;
    uint8_t m_nKind : 3;
    uint8_t m_nUnk : 5;
    uint8_t m_unk9[7];
};
static_assert(sizeof(ConCommandCallbackEntry_t) == 0x10, "ConCommandCallbackEntry_t size");

void DefaultCommandCompletion();
extern const char* g_pszEmptyString;
extern ConCommandBase* g_pConCommandList;
extern void* g_pConCommandRegistry;

class ConCommand : public ConCommandBase {
public:
    ConCommand(const char* pszName, FnCommandCallback_t pfnCommand, const char* pszHelpString, uint64_t nFlags,
               FnCommandCompletionCallback_t pfnCompletion);
    ConCommand(const char* pszName, FnCommandCallbackV1_t pfnCommand, const char* pszHelpString, uint64_t nFlags,
               FnCommandCompletionCallback_t pfnCompletion);
    ConCommand(const char* pszName, ICommandCallback* pCallback, const char* pszHelpString, uint64_t nFlags,
               ICommandCompletionCallback* pCommandCompletionCallback);
    virtual ~ConCommand();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_10();
    virtual void Register(); // slot 12 (+0x60)

    FnCommandCompletionCallback_t m_pfnCompletion; // 0x30
    uint8_t m_bHasCompletion : 1;                  // 0x38
    uint8_t m_bUnk38b1 : 1;
    CUtlVector<ConCommandCallbackEntry_t> m_Callbacks; // 0x40
    ConCommand* m_pSelf;                           // 0x58
};

// A console command and its callback from ONE definition (public Source SDK tier1/convar.h CON_COMMAND / CON_COMMAND_F:
// forward declaration, registration object, then the callback's body). The registration object is named g_<name>
// because the recorded registration initialisers are `??__Eg_<name>@@YAXXZ` (guess: the SDK calls it <name>_command);
// the callback takes the context and the argument list (FnCommandCallback_t).
#define CON_COMMAND_F(name, description, flags)                                        \
    static void name(const CCommandContext& context, const CCommand& args);             \
    static ConCommand g_##name(#name, name, description, flags, nullptr);               \
    static void name(const CCommandContext& context, const CCommand& args)
#define CON_COMMAND(name, description) CON_COMMAND_F(name, description, 0)
