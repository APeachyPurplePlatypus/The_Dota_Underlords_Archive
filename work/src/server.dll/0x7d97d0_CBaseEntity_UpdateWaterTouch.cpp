// src: guess - CBaseEntity::UpdateWaterTouch (server.dll:0x7d97d0, 325 B across 4 unwind chunks)
//      schema CBaseEntity fields m_MoveType (+0x20d), m_nWaterTouch (+0x20e), m_nSlimeTouch (+0x20f),
//      m_nWaterLevel (+0x331, CNetworkVar), m_nWaterType (+0x33b); public Source SDK SetWaterType/SetWaterLevel pattern.

#include "source2/server_entities.h"

static constexpr uint8_t MOVETYPE_VPHYSICS = 6;
static constexpr uint64_t CONTENTS_WATER = 0x8000ULL;
static constexpr uint64_t CONTENTS_SLIME = 0x10000ULL;

// server.dll:0x7d97d0 (325 B)
void CBaseEntity::UpdateWaterTouch(int32_t nAction, uint64_t nContents) {
    switch (nAction) {
    case 0:
        if (nContents == 0 || (nContents & CONTENTS_WATER) != 0) {
            ++m_nWaterTouch;
        }
        if ((nContents & CONTENTS_SLIME) != 0) {
            ++m_nSlimeTouch;
        }
        break;
    case 1:
        if (nContents == 0 || (nContents & CONTENTS_WATER) != 0) {
            --m_nWaterTouch;
        }
        if ((nContents & CONTENTS_SLIME) != 0) {
            --m_nSlimeTouch;
        }
        break;
    default:
        return;
    }

    if (m_MoveType != MOVETYPE_VPHYSICS) {
        return;
    }

    uint64_t nWaterType = 0;
    if (m_nWaterTouch > 0) {
        nWaterType |= CONTENTS_WATER;
    }
    if (m_nSlimeTouch > 0) {
        nWaterType |= CONTENTS_SLIME;
    }

    if (nWaterType == 0) {
        m_nWaterLevel = 0;
        m_nWaterType = 0;
    } else {
        m_nWaterLevel = 1;
        m_nWaterType = 0;
        if ((nWaterType & CONTENTS_WATER) != 0) {
            m_nWaterType |= 1;
        }
        if ((nWaterType & CONTENTS_SLIME) != 0) {
            m_nWaterType |= 2;
        }
    }
}
