#pragma once
// src: function-local static client.dll:0x1198aa0 (guard 0x1198a98, atexit destructor 0xc76560); str
// "saves/dac_reward_item_def_levels.kv3" (0x64d260), "currentlevel_event_%u".
// What the client remembers about the rewards of the current event; the reached level is kept in a KeyValues3 file.

#include "tier1/utlhashmaplarge.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3;

// guess: the class name and every member name
class CEventDataCore {
public:
    CEventDataCore();
    ~CEventDataCore();

    void OnCacheInvalidated(); // src: client.dll:0x64d260 (saves the level of the current event)

private:
    CUtlHashMapLarge<uint32_t, uint32_t> m_mapUnknown00;             // +0x00
    CUtlHashMapLarge<CUtlString, CUtlVector<uint32_t>> m_mapUnknown58; // +0x58
    int m_nCurrentLevel = 0;            // +0xb0
    bool m_bUnknownb4 = false;          // +0xb4
    KeyValues3* m_pSavedLevels = nullptr; // +0xb8 the content of the file
    void* m_pUnknownc0 = nullptr;       // +0xc0
    void* m_pUnknownc8 = nullptr;       // +0xc8
};
static_assert(sizeof(CEventDataCore) == 0xd0, "CEventDataCore size");

extern CEventDataCore* GetEventDataCore(); // src: client.dll:0x64c1c0
