// src: public Source SDK game/client/in_joystick.cpp (CS:GO era): ResponseCurveLook, ResponseCurveLookAccelerated, AutoAimDampening,
//      envelope_t; str "In:%f Out:%f Frametime:%f\n"; convar names from their registrations client.dll:0x4ece1..0x50354.
#include "../../include/source2/client_gamemovement.h"
#include <math.h>

__declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

// guess: name. A convar of the new kind: a pointer to its value and its string token.
template <class T>
struct CConVarValue {
    T Get() const { return *m_pValue; }

    const T* m_pValue;
    uint32_t m_nToken;
};

extern CConVarValue<float> joy_lowend;       // src: client.dll:0x1173398
extern CConVarValue<float> joy_lowmap;       // src: client.dll:0x11733a8
extern CConVarValue<float> joy_accelscale;   // src: client.dll:0x11733b8
extern CConVarValue<float> joy_accelmax;     // src: client.dll:0x11733c8
extern CConVarValue<float> joy_pegged;       // src: client.dll:0x11733d8
extern CConVarValue<bool> joy_virtual_peg;   // src: client.dll:0x11733e8
extern CConVarValue<float> joy_accel_filter; // src: client.dll:0x11733f8
extern ConVar joy_display_input;             // src: client.dll:0x1173490
extern ConVar joy_autoaimdampenrange;        // src: client.dll:0x1173520
extern ConVar joy_autoaimdampen;             // src: client.dll:0x11735b0

enum { PITCH = 0, YAW = 1 };

struct envelope_t {
    float envelopeScale[2]; // +0x00
    bool peggedAxis[2];     // +0x08 the stick was pushed to its edge
    bool peggedNegative[2]; // +0x0a and on which side
};
static_assert(sizeof(envelope_t) == 0x0c, "envelope_t size");

extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8

extern envelope_t s_envelope[]; // src: client.dll:0x11814d0, one for each split screen slot

// Help the user stay on target if the feature is enabled and the user is not making a gross stick movement.
static float AutoAimDampening(float x, int axis, float dist) {
    if (joy_autoaimdampen.GetFloat() > 0.0f && fabsf(x) < joy_autoaimdampenrange.GetFloat()) {
        C_BasePlayer* pLocalPlayer = g_pLocalPlayer;
        if (pLocalPlayer) {
            if (pLocalPlayer->m_Local.m_bAutoAimTarget)
                return joy_autoaimdampen.GetFloat();
        }
    }
    return 1.0f; // No dampening.
}

// client.dll:0x865c20 (471 B)
float ResponseCurveLookAccelerated(int nSlot, float x, int axis, float otherAxis, float dist, float frameTime) {
    nSlot = nSlot <= 0 ? 0 : nSlot;
    envelope_t& envelope = s_envelope[nSlot];
    float input = x;
    bool bStickIsPhysicallyPegged = (dist >= joy_pegged.Get());

    // Make X positive to make things easier, just remember whether we have to flip it back!
    bool negative = false;
    if (x < 0.0f) {
        negative = true;
        x *= -1;
    }

    if (axis == YAW && joy_virtual_peg.Get()) {
        if (x >= 0.95f) {
            // User has pegged the stick
            envelope.peggedAxis[axis] = true;
            envelope.peggedNegative[axis] = negative;
        }

        if (envelope.peggedAxis[axis] == true) {
            // User doesn't have the stick pegged on this axis, but they used to.
            // If the stick is physically pegged, pretend this axis is still pegged.
            if (bStickIsPhysicallyPegged && negative == envelope.peggedNegative[axis])
                x = 1.0f;
            else
                envelope.peggedAxis[axis] = false;
        }
    }

    if (x > joy_lowend.Get()) {
        float highmap = 1.0f - joy_lowmap.Get();
        float xNormal = x - joy_lowend.Get();

        float factor = xNormal / (1.0f - joy_lowend.Get());
        x = joy_lowmap.Get() + highmap * factor;

        // Accelerate.
        if (envelope.envelopeScale[axis] < 1.0f) {
            envelope.envelopeScale[axis] += frameTime * joy_accelscale.Get();
            if (envelope.envelopeScale[axis] > 1.0f)
                envelope.envelopeScale[axis] = 1.0f;
        }

        float delta = x - joy_lowmap.Get();
        x = joy_lowmap.Get() + (delta * envelope.envelopeScale[axis]);
    } else {
        // Shut off acceleration
        envelope.envelopeScale[axis] = 0.0f;
        float factor = x / joy_lowend.Get();
        x = joy_lowmap.Get() * factor;
    }

    x *= AutoAimDampening(input, axis, dist);

    if (axis == YAW && x > 0.0f && joy_display_input.GetInt())
        Msg("In:%f Out:%f Frametime:%f\n", input, x, frameTime);

    if (negative)
        x *= -1;

    return x;
}

// The default curve, expanded in ResponseCurveLook
static float ResponseCurveLookDefault(int nSlot, float x, int axis, float otherAxis, float dist, float frameTime) {
    nSlot = nSlot <= 0 ? 0 : nSlot;
    envelope_t& envelope = s_envelope[nSlot];
    float input = x;
    float flStickDistance = sqrtf(x * x + otherAxis * otherAxis);
    bool bStickIsPhysicallyPegged = (flStickDistance >= joy_pegged.Get());

    // Make X positive to make things easier, just remember whether we have to flip it back!
    bool negative = false;
    if (x < 0.0f) {
        negative = true;
        x *= -1;
    }

    if (bStickIsPhysicallyPegged && x > joy_accel_filter.Get()) {
        x = MAX(joy_lowmap.Get(), x);
        // Accelerate.
        const float flAccelMax = joy_accelmax.Get();
        if (envelope.envelopeScale[axis] < flAccelMax) {
            envelope.envelopeScale[axis] += frameTime * joy_accelscale.Get();
            if (envelope.envelopeScale[axis] > flAccelMax)
                envelope.envelopeScale[axis] = flAccelMax;
        }

        float delta = x - joy_lowmap.Get();
        x = joy_lowmap.Get() + (delta * envelope.envelopeScale[axis]);
    } else {
        // Shut off acceleration
        envelope.envelopeScale[axis] = 0.0f;
        float factor = x / joy_lowend.Get();
        x = joy_lowmap.Get() * factor;
    }

    x *= AutoAimDampening(input, axis, dist);

    if (axis == YAW && input != 0.0f && joy_display_input.GetInt())
        Msg("In:%f Out:%f Frametime:%f\n", input, x, frameTime);

    if (negative)
        x *= -1;

    return x;
}

// client.dll:0x865e00 (469 B)
float ResponseCurveLook(int nSlot, int curve, float x, int axis, float otherAxis, float dist, float frameTime) {
    switch (curve) {
    default:
        return ResponseCurveLookAccelerated(nSlot, x, axis, otherAxis, dist, frameTime);
    case 1:
        return ResponseCurveLookDefault(nSlot, x, axis, otherAxis, dist, frameTime);
    }
}
