// FUN_03c730 (server.dll): file-scope dynamic initializer. Constructs one static
// registration object (flags 0x2000, help text), then tail-calls atexit with its
// destructor.
// src: str "sv_timeout_nogcconnection"
//
//   constructor  FUN_00bdad60  (this, name, data, flags = 0x2000, help)
//   destructor   FUN_00c3c180  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

// .rdata objects (types and contents not recovered; the help string is long).
extern const char g_sv_timeout_nogcconnection_data[];
extern const char g_sv_timeout_nogcconnection_help[];

static ConVar g_sv_timeout_nogcconnection("sv_timeout_nogcconnection", g_sv_timeout_nogcconnection_data, 0x2000, g_sv_timeout_nogcconnection_help);
