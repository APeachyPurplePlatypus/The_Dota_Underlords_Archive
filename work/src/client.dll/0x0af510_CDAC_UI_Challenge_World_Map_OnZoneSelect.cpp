// src: str "file://{resources}/layout/dac_ui_challenge_world_map.xml" (registered in ctor 0x0a5870); guess - event handler
// Reconstructed CDAC_UI_Challenge_World_Map::OnZoneSelect (client.dll:0x0af510, 76 B).

#include <stdlib.h>

class CDAC_UI_Challenge_World_Map {
public:
    void SelectZone(int nZone); // src: client.dll:0x0afb30
};

bool CDAC_UI_Challenge_World_Map_OnZoneSelect(CDAC_UI_Challenge_World_Map* pSelf, int nZone) {
    if (nZone < 1 || nZone > 4) {
        nZone = abs(rand()) % 4 + 1;
    }
    pSelf->SelectZone(nZone);
    return true;
}
