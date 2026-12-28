#pragma once
// src: public Source SDK studio.h animevent_t and eventlist.h, with the options as KeyValues3 (server.dll:0x7c4db0, 0x6f7500)
//      and full 0x30-byte queued record layout from server.dll:0xba1095..0xba10bf, 0x6fdac7, 0x6fe00b/0x6fe022, 0x71fb90.
#include <stddef.h>
#include <stdint.h>

class CBaseEntity;
struct KeyValues3;

#define AE_TYPE_NEWEVENTSYSTEM 1 // public Source SDK eventlist.h tests the type before the event number

// src: registered with these numbers by EventList_RegisterSharedEvents (server.dll:0x6edfb0)
enum { AE_NPC_WEAPON_FIRE = 14, AE_RAGDOLL = 37, AE_WPN_PLAYWPNSOUND = 47 };

struct animevent_t {
    int32_t event;        // +0x00
    KeyValues3* options;  // +0x08
    float cycle;          // +0x10
    float eventtime;      // +0x14 (sort key in server.dll:0x71fb90 / client.dll:0x610d00)
    int32_t type;         // +0x18
    CBaseEntity* pSource; // +0x20 (src: server.dll:0x6fdac7, 0xba1095..0xba10bf)
    int32_t nOrder;       // +0x28 (tie-break order in server.dll:0x71fb90 / client.dll:0x610d00; guess: name)
    bool bHandled;        // +0x2c (src: server.dll:0x6fe00b, 0x6fe022; guess: name)
};
static_assert(offsetof(animevent_t, eventtime) == 0x14, "animevent_t::eventtime");
static_assert(offsetof(animevent_t, pSource) == 0x20, "animevent_t::pSource");
static_assert(offsetof(animevent_t, nOrder) == 0x28, "animevent_t::nOrder");
static_assert(offsetof(animevent_t, bHandled) == 0x2c, "animevent_t::bHandled");
static_assert(sizeof(animevent_t) == 0x30, "animevent_t size");
