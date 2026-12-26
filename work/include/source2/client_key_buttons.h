#pragma once
// src: public Source SDK game/client/kbutton.h (split-screen form: kbutton_t::Split_t, GetPerUser) and in_main.cpp;
//      client.dll:0x826c50 (KeyDown), 0x826d90 (KeyUp), 0x827a40 (KeyState).

#include <stddef.h>
#include <stdint.h>

#define MAX_SPLITSCREEN_PLAYERS 1

extern uint32_t g_nInputActionFrame; // src: client.dll:0x118f5e0 guess: name

// guess: names. The state of one input action for one player; the two impulses count only in the frame they were made in.
struct InputActionState_t {
    uint32_t m_nFlags : 3;  // +0x00
    uint32_t m_nFrame : 29;
    bool m_bPressed;  // +0x04
    bool m_bReleased; // +0x05
    bool m_bDown;     // +0x06

    // RULE-EXCEPTION: filler-member, 12 bytes no recorded function reads
    uint8_t m_Unknown07[0x0c];
};
static_assert(sizeof(InputActionState_t) == 0x14, "InputActionState_t size");

struct InputAction_t { // guess: name
    // RULE-EXCEPTION: filler-member, 28 bytes no recorded function reads
    uint8_t m_Unknown00[0x1c];
    InputActionState_t m_State[MAX_SPLITSCREEN_PLAYERS]; // +0x1c

    bool WasPressed(int nSlot) const { return m_State[nSlot].m_nFrame == g_nInputActionFrame ? m_State[nSlot].m_bPressed : false; }
    bool WasReleased(int nSlot) const { return m_State[nSlot].m_nFrame == g_nInputActionFrame ? m_State[nSlot].m_bReleased : false; }
    bool IsDown(int nSlot) const { return m_State[nSlot].m_bDown; }
};
static_assert(offsetof(InputAction_t, m_State) == 0x1c, "InputAction_t::m_State");

struct kbutton_t {
    struct Split_t {
        // key nums holding it down
        int down[2]; // +0x00
        // low bit is down state
        int state; // +0x08
    };

    Split_t m_PerUser[MAX_SPLITSCREEN_PLAYERS]; // +0x00
    InputAction_t* m_pAction;                   // +0x10 guess: name; the input action bound to this button, if any

    // guess: name. Takes the state of the bound action over (down, impulse down and impulse up) and returns the player's part.
    Split_t* GetPerUser(int nSlot)
    {
        Split_t* data = &m_PerUser[static_cast<unsigned int>(nSlot) < MAX_SPLITSCREEN_PLAYERS ? nSlot : 0];
        if (m_pAction) {
            data->state &= ~1;
            data->state |= (data->down[0] || data->down[1]) ? 1 : 0;

            bool bDown = m_pAction->IsDown(nSlot);
            bool bPressed = m_pAction->WasPressed(nSlot);
            bool bReleased = m_pAction->WasReleased(nSlot);
            if (bReleased)
                bDown = false;
            data->state |= (bDown ? 1 : 0) | (bReleased ? 4 : 0) | (bPressed ? 2 : 0);
        }
        return data;
    }
};
static_assert(offsetof(kbutton_t, m_pAction) == 0x10, "kbutton_t::m_pAction");

class CInput { // public SDK input.h
public:
    void KeyDown(int nSlot, kbutton_t* b, const char* c); // src: client.dll:0x826c50
    void KeyUp(int nSlot, kbutton_t* b, const char* c);   // src: client.dll:0x826d90
    float KeyState(int nSlot, kbutton_t* key);            // src: client.dll:0x827a40
};
