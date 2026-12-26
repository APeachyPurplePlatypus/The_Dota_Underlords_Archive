// src: str "Three keys down for a button '%c' '%c' '%s'!\n"; public Source SDK game/client/in_main.cpp KeyDown, KeyUp and
//      CInput::KeyState (split-screen form); callers client.dll:0x826ed3, 0x826f03, 0x827c9d.
//      The object pointer is never read. // guess: class and helper names
#include <stdint.h>
#include <stdlib.h>
#include "../../include/source2/client_key_buttons.h"

extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...);

// client.dll:0x826c50 (317 B)
void CInput::KeyDown(int nSlot, kbutton_t* b, const char* c)
{
    nSlot = nSlot <= 0 ? 0 : nSlot;
    kbutton_t::Split_t* data = b->GetPerUser(nSlot);

    int k = -1;
    if (c && c[0])
        k = atoi(c);

    if (k == data->down[0] || k == data->down[1])
        return; // repeating key

    if (!data->down[0])
        data->down[0] = k;
    else if (!data->down[1])
        data->down[1] = k;
    else {
        if (c && c[0])
            DevMsg(1, "Three keys down for a button '%c' '%c' '%s'!\n", data->down[0], data->down[1], c);
        return;
    }

    if (data->state & 1)
        return; // still down
    data->state |= 1 + 2; // down + impulse down
}

// client.dll:0x826d90 (286 B)
void CInput::KeyUp(int nSlot, kbutton_t* b, const char* c)
{
    nSlot = nSlot <= 0 ? 0 : nSlot;
    kbutton_t::Split_t* data = b->GetPerUser(nSlot);

    if (!c || !c[0]) {
        // typed manually at the console, assume for unsticking, so clear all
        data->down[0] = data->down[1] = 0;
        data->state = 4; // impulse up
        return;
    }

    int k = atoi(c);

    if (data->down[0] == k)
        data->down[0] = 0;
    else if (data->down[1] == k)
        data->down[1] = 0;
    else
        return; // key up without coresponding down (menu pass through)

    if (data->down[0] || data->down[1])
        return; // some other key is still holding it down

    if (!(data->state & 1))
        return; // still up (this should not happen)

    data->state &= ~1; // now up
    data->state |= 4;  // impulse up
}

// client.dll:0x827a40 (316 B)
float CInput::KeyState(int nSlot, kbutton_t* key)
{
    nSlot = nSlot <= 0 ? 0 : nSlot;
    kbutton_t::Split_t* data = key->GetPerUser(nSlot);

    float val = 0.0f;
    int impulsedown = data->state & 2;
    int impulseup = data->state & 4;
    int down = data->state & 1;

    if (impulsedown && !impulseup) {
        // pressed and held this frame?
        val = down ? 0.5f : 0.0f;
    }

    if (impulseup && !impulsedown) {
        // released this frame?
        val = down ? 0.0f : 0.0f;
    }

    if (!impulsedown && !impulseup) {
        // held the entire frame?
        val = down ? 1.0f : 0.0f;
    }

    if (impulsedown && impulseup) {
        if (down) {
            // released and re-pressed this frame
            val = 0.75f;
        } else {
            // pressed and released this frame
            val = 0.25f;
        }
    }

    // clear impulses
    data->state &= 1;
    return val;
}
