#pragma once
// src: str ("Reset all lesson display and success counts.\n", "Open lessons...\n", "Run lessons (Displayed / Success)...\n" in client.dll)
//      The console commands of the game instructor (Source 2 FnCommandCallback_t).
#include "client_game_instructor.h"

struct CCommandContext;
struct CCommand;
void ConCmd_gameinstructor_reset_counts(const CCommandContext& ctx, const CCommand& args);      // src: client.dll:0x7fafb0
void ConCmd_gameinstructor_dump_open_lessons(const CCommandContext& ctx, const CCommand& args); // src: client.dll:0x7fb040
void ConCmd_gameinstructor_dump_run_lessons(const CCommandContext& ctx, const CCommand& args);  // src: client.dll:0x7fb140
