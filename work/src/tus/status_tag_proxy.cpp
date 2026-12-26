// src: RTTI .?AVCStatusTagProxy@@ slot 0. Shared code: server.dll:0x6f13f0, client.dll:0x5e4820 (160 B).
#include "source2/status_tag_proxy.h"

// Compiled in anim_tag_table_removeall.cpp: server.dll:0x431d30, client.dll:0x087280.
extern template void StatusTagCallbackTable_t::RemoveAll();

// guess: name; emits the virtual destructor of the class
CStatusTagProxy* CreateStatusTagProxy() { return new CStatusTagProxy(); }
