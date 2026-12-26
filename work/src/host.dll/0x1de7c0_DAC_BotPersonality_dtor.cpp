// src: RTTI .?AUDAC_BotPersonality_t@@ (host.dll:0x1de7c0, 800 B, vtable 0x33cc48, base IDACGameDefinition vtable 0x33d250)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

template <class K, class V>
class CUtlHashtableOwned : public CUtlHashtable<K, V> {
public:
    ~CUtlHashtableOwned() {
        int nCount = this->m_nCount;
        if (nCount != 0) {
            int nAlloc = this->m_table.NumAllocated();
            typename CUtlHashtable<K, V>::Entry_t* pBase = this->m_table.Base();
            for (int i = nAlloc - 1; i >= 0; --i) {
                if (static_cast<int32_t>(pBase[i].m_nFlagsAndHash) >= 0) {
                    pBase[i].m_nFlagsAndHash = 0x80000000u;
                    if (--nCount == 0) {
                        break;
                    }
                }
            }
            this->m_nCount = 0;
        }
    }
};

struct DAC_BotPersonality_t : public IDACGameDefinition {
    int32_t m_nID;
    int32_t m_nHeroID;
    const char* m_pszName;
    uint32_t m_nFlags;
    int32_t m_nSortOrder;
    CUtlVector<int> m_vecPreferredSynergies;
    const char* m_pszDisplayName;
    const char* m_pszAvatar;
    CUtlVector<int> m_vecDislikedSynergies;
    CUtlVector<int> m_vecPreferredUnits;
    CUtlVector<int> m_vecDislikedUnits;
    CUtlVector<int> m_vecPreferredItems;
    CUtlHashtableOwned<int, int> m_mapSynergyWeights;
    CUtlHashtableOwned<int, int> m_mapUnitWeights;
    CUtlString m_strPersona;
    void* m_pExtra;
};
static_assert(sizeof(DAC_BotPersonality_t) == 0xf8, "DAC_BotPersonality_t size");
static_assert(offsetof(DAC_BotPersonality_t, m_vecPreferredSynergies) == 0x20, "m_vecPreferredSynergies");
static_assert(offsetof(DAC_BotPersonality_t, m_vecDislikedSynergies) == 0x48, "m_vecDislikedSynergies");
static_assert(offsetof(DAC_BotPersonality_t, m_vecPreferredUnits) == 0x60, "m_vecPreferredUnits");
static_assert(offsetof(DAC_BotPersonality_t, m_vecDislikedUnits) == 0x78, "m_vecDislikedUnits");
static_assert(offsetof(DAC_BotPersonality_t, m_vecPreferredItems) == 0x90, "m_vecPreferredItems");
static_assert(offsetof(DAC_BotPersonality_t, m_mapSynergyWeights) == 0xa8, "m_mapSynergyWeights");
static_assert(offsetof(DAC_BotPersonality_t, m_mapUnitWeights) == 0xc8, "m_mapUnitWeights");
static_assert(offsetof(DAC_BotPersonality_t, m_strPersona) == 0xe8, "m_strPersona");

DAC_BotPersonality_t* CreateBotPersonality() {
    return new DAC_BotPersonality_t();
}
