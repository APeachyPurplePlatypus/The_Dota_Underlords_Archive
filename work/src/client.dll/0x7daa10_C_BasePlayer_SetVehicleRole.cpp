// src: RTTI .?AVC_BasePlayer@@; str "vehicleRole %i\n" (client.dll:0xe6af18); schema C_BasePlayer (m_hVehicle +0xf28, m_nSplitScreenSlot +0x1410)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

class IEngineClientVehicleCmd {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void ClientCmd_Unrestricted(int nSlot, const char* pszCmd); // slot 18 (+0x90)
};

extern IEngineClientVehicleCmd* g_pEngineClientVehicleCmd; // src: client.dll:0x118e828

// Local non-virtual extension for C_BasePlayer::SetVehicleRole without editing shared headers.
class C_BasePlayerVehicleRole : public C_BasePlayer {
public:
    // src: str - sends "vehicleRole %i\n" client command when in a vehicle (client.dll:0x7daa10, 182 B)
    void SetVehicleRole(int nRole);
};

// client.dll:0x7daa10 (182 B)
void C_BasePlayerVehicleRole::SetVehicleRole(int nRole) {
    if (!GameEntityFromHandle(m_hVehicle)) {
        return;
    }
    if (nRole > 0) {
        return;
    }
    char szCmd[64];
    V_snprintf(szCmd, sizeof(szCmd), "vehicleRole %i\n", nRole);
    g_pEngineClientVehicleCmd->ClientCmd_Unrestricted(m_nSplitScreenSlot, szCmd);
}
