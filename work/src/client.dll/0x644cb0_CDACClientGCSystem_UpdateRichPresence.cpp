// src: str "Telling Steam not to update the app for the next %d seconds\n"; the interface is "SteamAppDisableUpdate001"
//      (stored by client.dll:0x642fb0)
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_gcsystem.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime

// src: Steamworks public SDK steam/isteamappdisableupdate.h
class ISteamAppDisableUpdate {
public:
    virtual void SetAppUpdateDisabledSecondsRemaining(int32_t nSeconds) = 0; // slot 0
};

extern ISteamAppDisableUpdate* g_pSteamAppDisableUpdate; // src: client.dll:0x118d2e8
extern CClientReconnectInfo g_ReconnectInfo;             // src: client.dll:0x10aea28 (the message of "reconnect.dat"); guess: name
extern double g_flAppUpdateDisabledUntil;                // src: client.dll:0x107f3e0 (-999.0); guess: name

// client.dll:0x644cb0
void CDACClientGCSystem::UpdateRichPresence() {
    const uint32_t k_nDisableSeconds = 900;  // guess: name
    const double k_flMinChange = 60.0;       // guess: name

    if (!g_pSteamAppDisableUpdate)
        return;

    uint32_t nSeconds = 0;
    double flUntil = 0.0;
    if ((m_pLobby && m_pLobby->m_eState == 1) ||
        (g_ReconnectInfo.has_server_steam_id() && m_unCompatibilityVersion == g_ReconnectInfo.compatibility_version())) {
        nSeconds = k_nDisableSeconds;
        flUntil = Plat_FloatTime() + k_nDisableSeconds;
    }
    const double flChange = fabs(flUntil - g_flAppUpdateDisabledUntil);
    if (flChange >= k_flMinChange) {
        g_flAppUpdateDisabledUntil = flUntil;
        g_pSteamAppDisableUpdate->SetAppUpdateDisabledSecondsRemaining(nSeconds);
        if (nSeconds) {
            if (flChange >= nSeconds)
                Msg("Telling Steam not to update the app for the next %d seconds\n", nSeconds);
        } else {
            Msg("Telling Steam it is safe to update the app\n");
        }
    }
}
