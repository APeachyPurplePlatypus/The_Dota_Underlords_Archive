// src: RTTI C_CDACGameRules, client.dll slot 22. The complete destructor is at 0x69b0e0.
#include "source2/client_cdac_gamerules.h"

// src: guess - alternate sized deallocation path, folded with empty functions at 0x074100.
void GameRulesSizedDelete(void* memory, size_t size);

// src: guess - explicit MSVC scalar deleting destructor ABI for the two deallocation modes.
extern "C" C_CDACGameRules* GameRulesDeletingDestructor(C_CDACGameRules* rules, unsigned flags) {
    rules->C_CDACGameRules::~C_CDACGameRules();
    if (flags & 1) {
        if (!(flags & 4))
            g_pMemAlloc->Free(rules);
        else
            GameRulesSizedDelete(rules, 0x128);
    }
    return rules;
}
