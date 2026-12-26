// src: RTTI (CPVSFilter::GetRecipientIndex 2-DLL open pair = 184 B, exact-refs:
//            server.dll:0x766d30 & client.dll:0x743600).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "source2/pvs_filter.h"

PVSPlayerSlot_t CPVSFilter::GetRecipientIndex(int nSlot) const {
    if (nSlot < 0 || nSlot >= GetRecipientCount()) {
        return PVSPlayerSlot_t(-1);
    }
    return PVSPlayerSlot_t(m_pRecipients[nSlot]);
}
