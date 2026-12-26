#pragma once
// The renderers that add player states to the game state integration update.
// src: RTTI .?AVCGameIntegrationDataRenderer_PrivatePlayerState_v1@@ (vtable client.dll:0xe52670) and
//      .?AVCGameIntegrationDataRenderer_PublicPlayerState_v1@@ (0xe52680). guess: base class name, member and method names.
#include <stddef.h>
#include <stdint.h>

#include "tier1/utlmap.h"

class CMsgGameStateIntegrationUpdate; // dac_gamemessages.pb.h

class IGameIntegrationDataRenderer {
public:
    // Adds the states that changed since the last call to the last block of the update.
    virtual void Render(CMsgGameStateIntegrationUpdate* pUpdate) = 0; // slot 0
};

class CGameIntegrationDataRenderer_PrivatePlayerState_v1 : public IGameIntegrationDataRenderer {
public:
    void Render(CMsgGameStateIntegrationUpdate* pUpdate) override; // src: client.dll:0x6e64f0

    int32_t m_nLastSequenceNumber; // +0x8
};

// The last sequence number that was sent, by player slot.
class CPlayerSequenceNumberMap : public CUtlMap<int32_t, int32_t, int32_t, CDefLess<int32_t> > {
public:
    // src: client.dll:0x188640 (the CUtlMap function of this name for two 32-bit types)
    int32_t Insert(const int32_t& nPlayerSlot, const int32_t& nSequenceNumber);

    void InsertOrReplace(int32_t nPlayerSlot, int32_t nSequenceNumber) {
        int32_t i = Find(nPlayerSlot);
        if (i != InvalidIndex())
            Element(i) = nSequenceNumber;
        else
            Insert(nPlayerSlot, nSequenceNumber);
    }
};

class CGameIntegrationDataRenderer_PublicPlayerState_v1 : public IGameIntegrationDataRenderer {
public:
    void Render(CMsgGameStateIntegrationUpdate* pUpdate) override; // src: client.dll:0x6e6180

    CPlayerSequenceNumberMap m_mapLastSequenceNumbers; // +0x8
};
