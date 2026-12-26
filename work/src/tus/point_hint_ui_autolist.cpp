// src: RTTI (IPointHintUiAutoList scalar deleting dtor 2-DLL pair = 288 B: server.dll:0x0a0440 & client.dll:0x084300);
//      atexit destructor of the static instance vector: server.dll:0xc390d0 (object 0x126f1e8), client.dll:0xc70750
//      (object 0x11440f8), 123 B each.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "source2/point_hint_ui_autolist.h"

IMPLEMENT_AUTO_LIST(IPointHintUiAutoList)
