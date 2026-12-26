// FUN_069610 (server.dll): file-scope dynamic initializer. Constructs one static
// registration object named "commentary_cvarsnotchanging" with flags 0 and no help
// or callback, then tail-calls atexit with its destructor.
// src: str "commentary_cvarsnotchanging"
//
//   constructor  FUN_00bda840  (this, name, data, flags = 0, help = 0, callback = 0)
//   destructor   FUN_00c42670  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

void FUN_0080d410(const CCommandContext& context, const CCommand& command);

static ConCommand g_commentary_cvarsnotchanging("commentary_cvarsnotchanging", FUN_0080d410, nullptr, 0, nullptr);
