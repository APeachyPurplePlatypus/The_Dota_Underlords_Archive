// src: str "set_base", "set_balance". CDACGameManager::Init (host.dll:0x1c2100) calls each function once, for the collection it has just loaded from one scripts/*.vdacdefs file; the
//      definition type of each file is the one of the table at the same offset of CDACGameManager (dac_game_manager.h, RTTI of host.dll).
// guess: names of the template and its methods.
#include "source2/dac_game_manager.h"

template <class T>
class CDACBalanceCollection {
public:
    bool LoadSet(int nSetIndex, const char* pszSetName);
    bool LoadSetWithPtr(int nSetIndex, const char* pszSetName, void* pContext);

    bool LoadBaseSets();
    bool LoadBaseSetsWithPtr(void* pContext);
};

template <class T>
bool CDACBalanceCollection<T>::LoadBaseSets() {
    LoadSet(0, "set_base");
    LoadSet(1, "set_balance");
    return true;
}

template <class T>
bool CDACBalanceCollection<T>::LoadBaseSetsWithPtr(void* pContext) {
    LoadSetWithPtr(0, "set_base", pContext);
    LoadSetWithPtr(1, "set_balance", pContext);
    return true;
}

template bool CDACBalanceCollection<DAC_SynergyData_t>::LoadBaseSets(); // src: host.dll:0x1c5850, scripts/synergies.vdacdefs, CDACGameManager +0x90
template bool CDACBalanceCollection<DAC_WaveData_t>::LoadBaseSets(); // src: host.dll:0x1c5890, scripts/waves.vdacdefs, CDACGameManager +0xa0
template bool CDACBalanceCollection<DACUnitDef>::LoadBaseSets(); // src: host.dll:0x1c58d0, scripts/units.vdacdefs, CDACGameManager +0xa8
template bool CDACBalanceCollection<UnderlordBuild_t>::LoadBaseSetsWithPtr(void*); // src: host.dll:0x1c5960, scripts/underlord_builds.vdacdefs, CDACGameManager +0xb8
template bool CDACBalanceCollection<DAC_BotData_t>::LoadBaseSets(); // src: host.dll:0x1c59b0, scripts/bots.vdacdefs, CDACGameManager +0xc0
template bool CDACBalanceCollection<DAC_BotDifficulty_t>::LoadBaseSets(); // src: host.dll:0x1c59f0, scripts/bots_difficulties.vdacdefs, CDACGameManager +0xc8
template bool CDACBalanceCollection<DAC_BotPersonality_t>::LoadBaseSets(); // src: host.dll:0x1c5a30, scripts/bots_personalities.vdacdefs, CDACGameManager +0xd0
