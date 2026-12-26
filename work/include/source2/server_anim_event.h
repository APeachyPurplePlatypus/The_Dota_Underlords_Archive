#pragma once
// src: public Source SDK studio.h animevent_t and eventlist.h, with the options as KeyValues3 (server.dll:0x7c4db0, 0x6f7500).
#include <stdint.h>

struct KeyValues3;

#define AE_TYPE_NEWEVENTSYSTEM 1 // public Source SDK eventlist.h tests the type before the event number

// src: registered with these numbers by EventList_RegisterSharedEvents (server.dll:0x6edfb0)
enum { AE_NPC_WEAPON_FIRE = 14, AE_RAGDOLL = 37, AE_WPN_PLAYWPNSOUND = 47 };

struct animevent_t {
    int32_t event;        // +0x00
    KeyValues3* options;  // +0x08
    float cycle;          // +0x10 guess: name, not read by the known handlers
    float eventtime;      // +0x14 guess: name, not read by the known handlers
    int32_t type;         // +0x18
};
