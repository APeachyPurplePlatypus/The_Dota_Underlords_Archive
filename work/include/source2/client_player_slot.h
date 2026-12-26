#pragma once
// PlayerSlot_t of the client's UI events (moved here from client_panorama_uievent_factories.h, so that a source can use it
// together with the generated dac_gamemessages.pb.h).
// src: RTTI .?AV?$CUIEvent1@VPlayerSlot_t@@@panorama@@ (client.dll; "V" = class)
#include <stdint.h>

// Matches tier1_rbtree_newnode_instances.cpp & panorama_uievent_instances.cpp identically (0 ODR)
class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    // compared as a value by CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find (client.dll:0x6ac3b0)
    bool operator==(const PlayerSlot_t& other) const { return other.m_nSlot == m_nSlot; }

    uint8_t m_nSlot;
};
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size");
