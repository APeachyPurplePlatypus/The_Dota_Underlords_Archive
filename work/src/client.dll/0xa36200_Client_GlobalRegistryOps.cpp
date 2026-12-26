// src: RTTI (.?AVCLabelledDebugHelper@@ in client.dll)
//      disasm (client.dll:0xa36200)
// Client global CUtlVector labelled debug-helper append operation.

#include "include/client_global_registry_ops.h"

void CClientLabelledDebugOps::AppendLabelEntry(const ClientDebugLabelRecord32_t& rEntry) {
    g_ClientLabelledDebugEntries.AddToTail(rEntry);
}
