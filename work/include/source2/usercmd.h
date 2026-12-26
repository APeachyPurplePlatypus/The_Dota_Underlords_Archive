#pragma once
// src: public Source SDK game/shared/usercmd.h CUserCmd and public/game/server/iplayerinfo.h CBotCmd (names);
//      server.dll:0x90a300 (assignment, all members), 0x8f4440 and 0x8f4730 (constructor, Reset, the members copied from a CBotCmd).

#include <stddef.h>
#include <stdint.h>

#include "mathlib/vector.h"

// guess: names. One of the four tracked objects a command carries. Offsets and types from its Reset.
struct UserCmdTrackedObject_t {
    UserCmdTrackedObject_t() { Reset(); }
    void Reset(); // src: server.dll:0x869e60 (447 B, no .pdata)

    Vector m_vecPos00;       // +0x00
    QAngle m_ang0C;          // +0x0c
    Vector m_vec18;          // +0x18
    Vector m_vec24;          // +0x24
    QAngle m_ang30;          // +0x30
    int32_t m_n3C;           // +0x3c
    Vector m_vec40;          // +0x40
    QAngle m_ang4C;          // +0x4c
    Vector m_vec58;          // +0x58
    Vector m_vec64;          // +0x64
    Vector m_vec70;          // +0x70
    float m_flValues7C[15];  // +0x7c, all set to 0
};
static_assert(sizeof(UserCmdTrackedObject_t) == 0xb8, "UserCmdTrackedObject_t size");

constexpr uint32_t USERCMD_TRACKED_COUNT = 4; // guess: name; unsigned: server.dll:0x8f4520 ends its loop with jb

class CUserCmd {
public:
    CUserCmd() { Reset(); }
    virtual ~CUserCmd() {}

    void Reset() {
        command_number = 0;
        tick_count = 0;
        viewangles.Init();
        forwardmove = 0.0f;
        sidemove = 0.0f;
        upmove = 0.0f;
        buttons = 0;
        impulse = 0;
        weaponselect = 0;
        weaponsubtype = 0;
        random_seed = 0;
        mousedx = 0;
        mousedy = 0;
        hasbeenpredicted = false;
        m_b45 = false;
        m_b46 = false;
        m_b47 = false;
        for (int i = 0; i < USERCMD_TRACKED_COUNT; i++) {
            m_bTrackedValid[i] = false;
            m_Tracked[i].Reset();
        }
        m_n32C = 0;
        m_fl330 = 0.0f;
        m_fl334 = 0.0f;
        m_fl338 = 0.0f;
        m_fl33C = 0.0f;
        m_fl340 = 0.0f;
    }

    CUserCmd& operator=(const CUserCmd& src); // src: server.dll:0x90a300

    int command_number;    // +0x08
    int tick_count;        // +0x0c
    QAngle viewangles;     // +0x10
    float forwardmove;     // +0x1c
    float sidemove;        // +0x20
    float upmove;          // +0x24
    uint64_t buttons;      // +0x28
    uint8_t impulse;       // +0x30
    int weaponselect;      // +0x34
    int weaponsubtype;     // +0x38
    int random_seed;       // +0x3c
    short mousedx;         // +0x40
    short mousedy;         // +0x42
    bool hasbeenpredicted; // +0x44
    bool m_b45;            // +0x45 the names of the next ones are not known
    bool m_b46;            // +0x46
    bool m_b47;            // +0x47
    bool m_bTrackedValid[USERCMD_TRACKED_COUNT];             // +0x48 guess: name
    UserCmdTrackedObject_t m_Tracked[USERCMD_TRACKED_COUNT]; // +0x4c guess: name
    int m_n32C;            // +0x32c the names of these are not known; int or float is a guess (Reset clears +0x330..+0x340 as one group)
    float m_fl330;           // +0x330
    float m_fl334;           // +0x334
    float m_fl338;           // +0x338
    float m_fl33C;           // +0x33c
    float m_fl340;           // +0x340
};
static_assert(sizeof(CUserCmd) == 0x348, "CUserCmd size");

// src: public Source SDK public/game/server/iplayerinfo.h; vtable server.dll:0xf5fcc8
class CBotCmd {
public:
    virtual ~CBotCmd() {}

    int command_number;    // +0x08
    int tick_count;        // +0x0c
    QAngle viewangles;     // +0x10
    float forwardmove;     // +0x1c
    float sidemove;        // +0x20
    float upmove;          // +0x24
    int buttons;           // +0x28
    uint8_t impulse;       // +0x2c
    int weaponselect;      // +0x30
    int weaponsubtype;     // +0x34
    int random_seed;       // +0x38
    short mousedx;         // +0x3c
    short mousedy;         // +0x3e
    bool hasbeenpredicted; // +0x40
};
static_assert(offsetof(CBotCmd, hasbeenpredicted) == 0x40, "CBotCmd::hasbeenpredicted");
