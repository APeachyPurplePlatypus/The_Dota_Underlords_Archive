#pragma once
// src: RTTI (.?AVCViewEffects@@ in client.dll; imp:tier0.dll!g_pMemAlloc;
//      client.dll:0x8a7f80, 0x8a8e90, 0x8a8f10)
// Canonical Source 2 CViewEffects header shared across
// client.dll:0x81b920_CSource2Client_StraightLine.cpp and 0x8a7f80_CViewEffects.cpp.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "gameeventmanager.h"
#include "gamemessage_hooks.h"
#include "tier1/splitscreenslot.h"
#include "tier1/utlvector.h"

// ---- public/shake.h (Source SDK 2013; the tilt of later branches) ----
enum ShakeCommand_t {
    SHAKE_START = 0,          // Starts the screen shake for all players within the radius.
    SHAKE_STOP,               // Stops the screen shake for all players within the radius.
    SHAKE_AMPLITUDE,          // Modifies the amplitude of an active screen shake for all players within the radius.
    SHAKE_FREQUENCY,          // Modifies the frequency of an active screen shake for all players within the radius.
    SHAKE_START_RUMBLEONLY,   // Starts a shake effect that only rumbles the controller, no screen effect.
    SHAKE_START_NORUMBLE,     // Starts a shake that does NOT rumble the controller.
};

struct ScreenShake_t {
    int command;       // +0x00
    float amplitude;   // +0x04
    float frequency;   // +0x08
    float duration;    // +0x0c
    Vector direction;  // +0x10
};
static_assert(sizeof(ScreenShake_t) == 0x1c, "ScreenShake_t size");

struct ScreenTilt_t {
    int command;       // +0x00
    bool easeInOut;    // +0x04
    QAngle angle;      // +0x08
    float duration;    // +0x14
    float time;        // +0x18
};
static_assert(sizeof(ScreenTilt_t) == 0x1c, "ScreenTilt_t size");

#define FFADE_IN 0x0001       // Just here so we don't pass 0 into the function
#define FFADE_OUT 0x0002      // Fade out (not in)
#define FFADE_MODULATE 0x0004 // Modulate (don't blend)
#define FFADE_STAYOUT 0x0008  // ignores the duration, stays faded out until new ScreenFade message received
#define FFADE_PURGE 0x0010    // Purges all other fades, replacing them with this one

#define SCREENFADE_FRACBITS 9 // which leaves 16-this for the integer part

struct ScreenFade_t {
    unsigned short duration; // +0x00 FIXED 16 bit, with SCREENFADE_FRACBITS fractional, seconds duration
    unsigned short holdTime; // +0x02 FIXED 16 bit, with SCREENFADE_FRACBITS fractional, seconds duration until reset (fade & hold)
    short fadeFlags;         // +0x04 flags
    Color color;             // +0x06 fade to color ( max alpha ); four separate bytes in the public SDK
};
static_assert(sizeof(ScreenFade_t) == 0x0a, "ScreenFade_t size");

// ---- game/client/view_effects.cpp: the active effects; field names from the data descriptions
//      (client.dll:0x8a62c0, 0x8a6520, 0x8a6930) ----
struct screenfade_t {
    float Speed;   // +0x00 How fast to fade (tics / second) (+ fade in, - fade out)
    float End;     // +0x04 When the fading hits maximum
    float Reset;   // +0x08 When to reset to not fading (for fadeout and hold)
    Color m_Color; // +0x0c Fade color
    int Flags;     // +0x10 Fading flags
    int m_nFadeID; // +0x14 guess: name (Fade client.dll:0x8a86d1 numbers them)
};
static_assert(sizeof(screenfade_t) == 0x18, "screenfade_t size");

struct screenshake_t {
    screenshake_t() : nShakeType(0) {}

    float endtime;            // +0x00
    float duration;           // +0x04
    float amplitude;          // +0x08
    float frequency;          // +0x0c
    float nextShake;          // +0x10
    Vector offset;            // +0x14
    float angle;              // +0x20
    int command;              // +0x24
    Vector direction;         // +0x28
    unsigned char nShakeType; // +0x34
};
static_assert(sizeof(screenshake_t) == 0x38, "screenshake_t size");

struct screentilt_t {
    bool easeInOut;  // +0x00
    QAngle angle;    // +0x04
    float starttime; // +0x10
    float endtime;   // +0x14
    float duration;  // +0x18
    float tiltTime;  // +0x1c
    Vector offset;   // +0x20
    int command;     // +0x2c
};
static_assert(sizeof(screentilt_t) == 0x30, "screentilt_t size");

// Seconds for the effects that run on rendered time: +0x20 outside simulation, the current time inside it. // guess: name
static inline float ReadClientRenderTime()
{
    CGlobalVarsClient* pVar = g_pClientGlobalVars;
    if (!pVar) {
        return 0.0f;
    }
    if (pVar->m_bInitialized) {
        return pVar->m_flCurTime;
    }
    return pVar->m_flInterpolatedFrameTime;
}

// guess: class name. The number of a fade, returned in memory (client.dll:0x8a88ce).
class CScreenFadeID {
public:
    CScreenFadeID(int nID = -1) : m_nID(nID) {}
    CScreenFadeID operator++(int) { return CScreenFadeID(m_nID++); }

    int m_nID;
};

class ISaveFull; // csave_block_ops.h

class IRestoreEmptyFields; // crestore_empty_fields.h: public IRestore

// src: game/client/view_effects.cpp (Source SDK 2013) and IViewEffects; slot order from the vtable client.dll:0xe9c868.
class CViewEffects {
public:
    virtual void Init(CSplitScreenSlot nSlot);                              // slot 0: client.dll:0x8a6fd0; called at 0x81af10
    virtual void Shutdown();                                                // slot 1: client.dll:0x8a72c0
    virtual void LevelInit();                                               // slot 2: client.dll:0x8a7380
    virtual void GetFadeParams(uint8_t* pR, uint8_t* pG, uint8_t* pB, uint8_t* pA, bool* pBlend); // slot 3: client.dll:0x8a8f10
    virtual void Shake(const ScreenShake_t& data);                          // slot 4: client.dll:0x8a81f0
    virtual CScreenFadeID Fade(const ScreenFade_t& data, int nID = -1);     // slot 5: client.dll:0x8a85f0
    virtual bool ClearFade(int nID);                                        // slot 6: client.dll:0x8a88e0 guess: name
    virtual void ClearPermanentFades();                                     // slot 7: client.dll:0x8a8de0
    virtual void ClearAllFades();                                           // slot 8: client.dll:0x8a8e90
    virtual void CalcShake();                                               // slot 9: client.dll:0x8a76a0
    virtual void ApplyShake(Vector& origin, QAngle& angles, float factor);  // slot 10: client.dll:0x8a7c60
    virtual void CalcTilt();                                                // slot 11: client.dll:0x8a7ce0
    virtual void ApplyTilt(QAngle& angles);                                 // slot 12: client.dll:0x8a7f80
    virtual void Save(ISaveFull* pSave);                                    // slot 13: client.dll:0x8a8f80
    virtual void Restore(IRestoreEmptyFields* pRestore, bool fCreatePlayers); // slot 14: client.dll:0x8a9070
    virtual void ClearAllShakes();                                          // slot 15: client.dll:0x8a8070
    virtual float GetShakeStrength(float flScale);                          // slot 16: client.dll:0x8a7cb0 guess: name
    virtual void Tilt(const ScreenTilt_t& data);                            // slot 17: client.dll:0x8a8410
    virtual void FadeCalculate();                                           // slot 18: client.dll:0x8a8980

    CViewEffects() : m_nSlot(0) {}
    ~CViewEffects(); // src: client.dll:0x8a6c00; the atexit thunk 0xc82440 calls it

    // guess: name; the body is ClearAllShakes' (public SDK) for the other list, expanded at 0x8a7394 and 0x8a8577
    void ClearAllTilts()
    {
        int nTiltCount = m_TiltList.Count();
        for (int i = 0; i < nTiltCount; i++) {
            delete m_TiltList.Element(i);
        }
        m_TiltList.Purge();
    }
    screenshake_t* FindLongestShake(); // src: client.dll:0x8a8100
    void CalcRandomShake(screenshake_t* pShake, float* pflRumbleAngle); // src: client.dll:0x8a7a40 guess: name

    CUtlVector<screenfade_t*> m_FadeList;     // +0x08
    CUtlVector<screenshake_t*> m_ShakeList;   // +0x20
    Vector m_vecShakeAppliedOffset;           // +0x38
    float m_flShakeAppliedAngle;              // +0x44
    CUtlVector<screentilt_t*> m_TiltList;     // +0x48
    QAngle m_vecTiltAppliedAngle;             // +0x60
    int32_t m_FadeColorRGBA[4];               // +0x6c
    bool m_bModulate;                         // +0x7c
    int32_t m_nSlot;                          // +0x80 guess: name (Init's argument, client.dll:0x8a6fee)
    CAutoGameMessageHooks m_MessageHooks;     // +0x88 guess: name (Init adds the shake and fade hooks)
};
static_assert(offsetof(CViewEffects, m_MessageHooks) == 0x88, "CViewEffects::m_MessageHooks offset");
static_assert(offsetof(CViewEffects, m_FadeList) == 0x08, "CViewEffects::m_FadeList offset");
static_assert(offsetof(CViewEffects, m_vecShakeAppliedOffset) == 0x38, "CViewEffects::m_vecShakeAppliedOffset offset");
static_assert(offsetof(CViewEffects, m_vecTiltAppliedAngle) == 0x60, "CViewEffects::m_vecTiltAppliedAngle offset");
static_assert(offsetof(CViewEffects, m_FadeColorRGBA) == 0x6c, "CViewEffects::m_FadeColorRGBA offset");
static_assert(offsetof(CViewEffects, m_bModulate) == 0x7c, "CViewEffects::m_bModulate offset");

// The one CViewEffects (guard client.dll:0x119ec8c, object 0x119ec90). // guess: name
// The keyword is inferred from the shipped code, it does not come from a public source: a plain inline function is not
// expanded by this compiler. All 22 uses are expanded, in the code at 0x2ced10, 0x639d38, 0x65f430, 0x73b820, 0x73bcc6,
// 0x7b44c0 (2), 0x7b4a56 (2), 0x7b7f50, 0x81b14e, 0x81b559, 0x81c390, 0x86e6ca, 0x86e932, 0x8a6d90, 0x8a6eb0, 0x8a7420,
// 0x8a7500, 0x8a9330, 0x8a9470 and 0x8a95c0; the only other reference is the atexit thunk 0xc82440.
// forceinline: expanded at all 22 use sites in client.dll (list above); no out-of-line copy found
__forceinline CViewEffects* GetViewEffects()
{
    static CViewEffects s_ViewEffects;
    return &s_ViewEffects;
}
