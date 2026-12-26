#pragma once
// Source 2 console command registration for game sources: the CON_COMMAND macros on the shared SDK-form classes of
// tier1/convar.h (ConCommandBase, ConCommand, ConVar, IConVar).
// (cc2, 2026-11-29: this file used to declare ConCommand on its own reduced ConCommandBase; that text is back in
// concommand_base.h, unchanged, for the older registration sources which include that header. A source includes
// either this file / tier1/convar.h or concommand_base.h, never both.)
#include "tier1/convar.h"

// A console command and its callback from ONE definition (public Source SDK tier1/convar.h CON_COMMAND / CON_COMMAND_F:
// forward declaration, registration object, then the callback's body). The registration object is named g_<name>
// because the recorded registration initialisers are `??__Eg_<name>@@YAXXZ` (guess: the SDK calls it <name>_command);
// the callback takes the context and the argument list (FnCommandCallback_t; constructor server.dll:0xbda840 /
// client.dll:0xbf8ea0).
#define CON_COMMAND_F(name, description, flags)                                        \
    static void name(const CCommandContext& context, const CCommand& args);             \
    static ConCommand g_##name(#name, name, description, flags, nullptr);               \
    static void name(const CCommandContext& context, const CCommand& args)
#define CON_COMMAND(name, description) CON_COMMAND_F(name, description, 0)
