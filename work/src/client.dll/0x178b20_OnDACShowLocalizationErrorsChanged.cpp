// src: str "dac_show_localization_errors" @ client.dll:0xd309e8 (ConVar callback registered by client.dll:0x013de0)
//      RTTI (.?AVCDACClientGCSystem@@ @ client.dll:0x11570b0)
//      client.dll:0x178b20 (76 B) - OnDACShowLocalizationErrorsChanged

#include <stdint.h>
#include "source2/tier1/convar.h"

enum EUniverse {
    k_EUniversePublic = 1,
};

// src: RTTI .?AVCDACClientGCSystem@@ (client.dll:0x11570b0); slot 40 (+0x140) is GetSteamUniverse()
class CDACClientGCUniverseBase {
public:
    virtual void GcSlot00(); virtual void GcSlot01(); virtual void GcSlot02(); virtual void GcSlot03();
    virtual void GcSlot04(); virtual void GcSlot05(); virtual void GcSlot06(); virtual void GcSlot07();
    virtual void GcSlot08(); virtual void GcSlot09(); virtual void GcSlot10(); virtual void GcSlot11();
    virtual void GcSlot12(); virtual void GcSlot13(); virtual void GcSlot14(); virtual void GcSlot15();
    virtual void GcSlot16(); virtual void GcSlot17(); virtual void GcSlot18(); virtual void GcSlot19();
    virtual void GcSlot20(); virtual void GcSlot21(); virtual void GcSlot22(); virtual void GcSlot23();
    virtual void GcSlot24(); virtual void GcSlot25(); virtual void GcSlot26(); virtual void GcSlot27();
    virtual void GcSlot28(); virtual void GcSlot29(); virtual void GcSlot30(); virtual void GcSlot31();
    virtual void GcSlot32(); virtual void GcSlot33(); virtual void GcSlot34(); virtual void GcSlot35();
    virtual void GcSlot36(); virtual void GcSlot37(); virtual void GcSlot38(); virtual void GcSlot39();
    virtual int32_t GetSteamUniverse(); // slot 40 (+0x140)
};

extern CDACClientGCUniverseBase g_DACClientGCSystem; // src: client.dll:0x11570b0

namespace panorama {
void SetShowLocalizationErrors(bool bShow); // src: client.dll:0xb12c40; guess: name
} // namespace panorama

// src: str "dac_show_localization_errors" (client.dll:0x178b20)
void OnDACShowLocalizationErrorsChanged(IConVar* pVar, const char* pOldValue, float flOldValue) {
    (void)pOldValue;
    (void)flOldValue;
    ConVar* pConVar = static_cast<ConVar*>(pVar);
    panorama::SetShowLocalizationErrors(
        pConVar->GetBool() && (&g_DACClientGCSystem)->GetSteamUniverse() != k_EUniversePublic);
}
