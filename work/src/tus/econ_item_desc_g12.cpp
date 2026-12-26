// src: RTTI (.?AVIEconItemDescription@@ in client.dll);
//      disasm client.dll:0x930c70 (66 B, Track B legacy src=None rebind).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/econ_item_desc_g12.h"

IEconItemDescription::~IEconItemDescription() { // src: client.dll:0x930c70 (??_G, 66 B)
}
