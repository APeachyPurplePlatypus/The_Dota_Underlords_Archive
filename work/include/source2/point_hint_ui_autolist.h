#pragma once
// src: RTTI (.?AVIPointHintUiAutoList@@ in server.dll & client.dll);
//      disasm server.dll:0x0a0440 & client.dll:0x084300 (144 B x2 = 288 B).
// Canonical Source 2 IPointHintUiAutoList header: DECLARE_AUTO_LIST( IPointHintUiAutoList ).

#include <stddef.h>
#include <stdint.h>
#include "util_autolist.h"

DECLARE_AUTO_LIST(IPointHintUiAutoList)
static_assert(sizeof(IPointHintUiAutoList) == 0x08, "IPointHintUiAutoList size");
