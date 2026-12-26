// src: guess - IGameSystem::InitAllSystems sorts factory indices before Init
// (host.dll 0x1e8929 calls std::_Sort_unchecked at 0x1ea060).
#include "source2/base_game_system_factory.h"
#include "source2/tier1/utlvector.h"
#include <algorithm>
#include <stdint.h>

struct SystemPriorityGreater {
    const CUtlVector<GameSystemEntry>& m_Factories;

    bool operator()(uint16_t a, uint16_t b) const {
        const int priority = m_Factories[a].m_pFactory->GetPriority();
        return priority > m_Factories[b].m_pFactory->GetPriority();
    }
};

void SortSystemIndices(uint16_t* first, uint16_t* last, const CUtlVector<GameSystemEntry>& factories) {
    std::sort(first, last, SystemPriorityGreater{factories});
}
