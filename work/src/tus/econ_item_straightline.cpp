// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVCSharedObject@GCSDK@@);
//      str ("Steam", "CEconItem::BAddToMessage::std::string");
//      imp:tier0.dll!g_VProfCurrentProfile, ?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, ?ExitScope@CVProfile@@QEAAXXZ;
//      disasm client.dll:0x8e2ba0 / server.dll:0x996840 (71 B x2), client.dll:0x8e3c60 / server.dll:0x9977e0 (192 B x2).
// Reconstructed Source 2 CEconItem::GetQuality & CEconItem::BAddToMessage (Track B canonical rebind).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/econ_item_straightline.h"

// client.dll:0x8e2ba0 (71 B), server.dll:0x996840 (71 B)
int32_t CEconItem::GetQuality() const {
    int32_t nQuality = m_unQuality;
    if (BIsEventOrStrangeQuality(nQuality) || nQuality == 4) {
        int32_t nOverride = CEconItemQualityHelper::ResolveOverrideQuality(this, nQuality);
        if (nOverride != -1) {
            nQuality = nOverride;
        }
    }
    return nQuality;
}

// client.dll:0x8e3c60 (192 B), server.dll:0x9977e0 (192 B)
bool CEconItem::BAddToMessage(std::string* pOutString) const {
    if (g_VProfCurrentProfile.m_nEnabled) {
        g_VProfCurrentProfile.EnterScope("CEconItem::BAddToMessage::std::string", 0, "Steam", false, 4);
        g_SharedEconItemMsg.Clear();
        SerializeToProtoBufItem(g_SharedEconItemMsg);
        bool bRes = g_SharedEconItemMsg.SerializeToString(pOutString);
        g_VProfCurrentProfile.ExitScope();
        return bRes;
    }
    g_SharedEconItemMsg.Clear();
    SerializeToProtoBufItem(g_SharedEconItemMsg);
    return g_SharedEconItemMsg.SerializeToString(pOutString);
}
