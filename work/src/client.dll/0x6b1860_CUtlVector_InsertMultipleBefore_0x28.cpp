// src: disasm; client.dll:0x6b1860 (CUtlVector<T>::InsertMultipleBefore(int, int, const T*)
//      called from CGameConfigurationDAC at client.dll:0x699e87, 0x699ea0, 0x699ebd, 0x699edc)

#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlvector.h"

// src: guess - 0x28-byte graphics/convar configuration entry used by CGameConfigurationDAC (client.dll:0x699930)
struct GameConfigSetting_t {
    uint32_t m_nSetting;   // +0x00
    uint32_t m_nMinTier;   // +0x04
    uint32_t m_nMaxTier;   // +0x08
    uint32_t m_nExtra;     // +0x0c
    void* m_pContext;      // +0x10
    uint64_t m_unValue;    // +0x18
    uint32_t m_eValueType; // +0x20
    uint32_t m_unFlags;    // +0x24

    GameConfigSetting_t() {
        memset(this, 0, sizeof(*this));
        m_eValueType = 13;
    }
};
static_assert(sizeof(GameConfigSetting_t) == 0x28, "GameConfigSetting_t size");

template int CUtlVector<GameConfigSetting_t>::InsertMultipleBefore(int, int, const GameConfigSetting_t*);
