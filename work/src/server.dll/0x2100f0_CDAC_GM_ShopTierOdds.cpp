// src: RTTI CDAC_GM_Normal (server.dll:0x2100f0, 255 B), RTTI CDAC_GM_Puzzle (server.dll:0x212910, 255 B).
// Both are the CDACGameMode vtable slot 85 override that CDAC_GM_Classic implements at server.dll:0x1d7450
// (work/src/server.dll/0x1d7450_CDAC_GM_Classic.cpp): a per-level table of shop tier odds (11 levels x 5 tiers)
// handed to CDACShopOddsVector(std::initializer_list<float>) (server.dll:0x1dd510).
// guess: method name taken from the Classic override in the same slot.
// Values read from the .rdata constants each function copies onto the stack.

#include "../../include/source2/server_dac_gm_classic.h"

class CDAC_GM_Normal {
public:
    CDACShopOddsVector GetShopTierOdds() const; // server.dll:0x2100f0 (255 B, slot 85)
};

class CDAC_GM_Puzzle {
public:
    CDACShopOddsVector GetShopTierOdds() const; // server.dll:0x212910 (255 B, slot 85)
};

// server.dll:0x2100f0 (255 B)
CDACShopOddsVector CDAC_GM_Normal::GetShopTierOdds() const {
    return CDACShopOddsVector({
        0.80f, 0.20f, 0.00f, 0.00f, 0.00f,
        0.70f, 0.30f, 0.00f, 0.00f, 0.00f,
        0.55f, 0.35f, 0.10f, 0.00f, 0.00f,
        0.45f, 0.40f, 0.15f, 0.00f, 0.00f,
        0.35f, 0.40f, 0.25f, 0.00f, 0.00f,
        0.25f, 0.35f, 0.35f, 0.05f, 0.00f,
        0.20f, 0.30f, 0.40f, 0.10f, 0.00f,
        0.18f, 0.24f, 0.35f, 0.20f, 0.03f,
        0.15f, 0.21f, 0.30f, 0.28f, 0.06f,
        0.12f, 0.18f, 0.28f, 0.32f, 0.10f,
        0.10f, 0.15f, 0.30f, 0.35f, 0.10f,
    });
}

// server.dll:0x212910 (255 B)
CDACShopOddsVector CDAC_GM_Puzzle::GetShopTierOdds() const {
    return CDACShopOddsVector({
        1.00f, 0.00f, 0.00f, 0.00f, 0.00f,
        0.70f, 0.30f, 0.00f, 0.00f, 0.00f,
        0.65f, 0.35f, 0.00f, 0.00f, 0.00f,
        0.50f, 0.35f, 0.15f, 0.00f, 0.00f,
        0.40f, 0.35f, 0.25f, 0.00f, 0.00f,
        0.35f, 0.30f, 0.30f, 0.05f, 0.00f,
        0.25f, 0.30f, 0.35f, 0.10f, 0.00f,
        0.22f, 0.27f, 0.35f, 0.15f, 0.01f,
        0.22f, 0.25f, 0.30f, 0.20f, 0.03f,
        0.15f, 0.21f, 0.28f, 0.30f, 0.06f,
        0.15f, 0.20f, 0.25f, 0.30f, 0.10f,
    });
}
