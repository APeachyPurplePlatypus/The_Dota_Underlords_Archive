// src: RTTI (.?AVConCommand@@, .?AVConCommandBase@@ in server.dll:0xbdb300 & client.dll:0xbf9a70);
//      imp:tier0.dll!g_pMemAlloc.
// Reconstructed Source 2 ConCommand::~ConCommand (paired 2-DLL server+client, 167 B x2, exact-refs).
// Reads frozen source2/concommand_base.h & source2/tier0_memalloc.h 100% read-only;
// zero new headers, zero frozen-header edits.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/concommand_base.h"

inline ConCommandBase::~ConCommandBase() {}

// The callback vector is destroyed as a member (~CUtlVector purges, then ~CUtlMemory purges again).
ConCommand::~ConCommand() {}
