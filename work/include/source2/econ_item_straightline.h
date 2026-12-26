#pragma once
// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVCSharedObject@GCSDK@@);
//      str ("Steam", "CEconItem::BAddToMessage::std::string");
//      imp:tier0.dll!g_VProfCurrentProfile, ?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, ?ExitScope@CVProfile@@QEAAXXZ;
//      disasm client.dll:0x8e2ba0 / server.dll:0x996840 (71 B x2), client.dll:0x8e3c60 / server.dll:0x9977e0 (192 B x2).
// Standalone helpers for CEconItem::GetQuality & CEconItem::BAddToMessage
// (uses canonical CEconItem from econ_item.h & CVProfile from loopmodegame.h).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "loopmodegame.h"
#include "econ_item.h"
#include "base_gcmessages.pb.h"

extern CSOEconItem g_SharedEconItemMsg; // src: client.dll:0x10c9650

struct CEconItemQualityHelper {
    static int32_t ResolveOverrideQuality(const IEconItemInterface* pItem, int32_t nQuality); // src: client.dll:0x918930
};

inline bool BIsEventOrStrangeQuality(int32_t nQuality) {
    switch (nQuality) {
    case 9:
    case 14:
    case 15:
    case 19:
        return true;
    default:
        return false;
    }
}
