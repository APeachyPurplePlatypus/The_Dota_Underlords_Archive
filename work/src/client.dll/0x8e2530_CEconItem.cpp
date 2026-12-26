// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVCSharedObject@GCSDK@@ in client.dll & server.dll)
// Reconstructed Source 2 CEconItem method (2-DLL, 2 RVAs / +32 B):
//   CEconItem::BUpdateFromNetwork (client:0x8e3c50 / server:0x9977d0, 16 B x2).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/econ_item.h"

// client.dll:0x8e3c50 / server.dll:0x9977d0 (16 B x2)
bool CEconItem::BUpdateFromNetwork(const GCSDK::CSharedObject& objUpdate) {
    *this = static_cast<const CEconItem&>(objUpdate);
    return true;
}
