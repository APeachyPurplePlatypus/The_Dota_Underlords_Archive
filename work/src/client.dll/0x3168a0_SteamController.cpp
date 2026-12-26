// client.dll:0x3168a0: the one CSteamController, constructed on first use.
#include "source2/client_steam_controller.h"

CSteamController& SteamController() {
    static CSteamController s_SteamController;
    return s_SteamController;
}
