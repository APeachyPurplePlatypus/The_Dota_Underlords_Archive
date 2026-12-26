#pragma once
// src: RTTI (.?AVCControllerHapticsManager@@ in client.dll:0x838400, 0x838490)
// Canonical Source 2 CControllerHapticsManager header (client.dll).

#include <stddef.h>
#include <stdint.h>

struct CHapticsDelegate {
    void* m_pObject;
    void* m_pfnHandler;
};
static_assert(sizeof(CHapticsDelegate) == 0x10, "CHapticsDelegate size");

class IHapticsEventDispatcher {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void RegisterHandler(int32_t nSlot, const CHapticsDelegate& del, void* pEventId, int32_t nFlags); // slot 12 (+0x60)
    virtual void UnregisterHandler(int32_t nSlot, const CHapticsDelegate& del, void* pEventId);               // slot 13 (+0x68)
};

class CHapticsConVarState {
public:
    virtual ~CHapticsConVarState();
    void* m_pNext;            // +0x08
    bool m_bRegistered;       // +0x10
    const char* m_pszName;    // +0x18
    const char* m_pszHelp;    // +0x20
    uint64_t m_nFlags;        // +0x28
    void* m_pIConVarSlot;     // +0x30
    void* m_pParent;          // +0x38
    const char* m_pszDefault; // +0x40
    char* m_pszString;        // +0x48
    int32_t m_StringLength;   // +0x50
    float m_fValue;           // +0x54
    int32_t m_nIntValue;      // +0x58
};
static_assert(offsetof(CHapticsConVarState, m_nIntValue) == 0x58, "CHapticsConVarState::m_nIntValue");

extern CHapticsConVarState* g_pHapticsConVar;              // src: client.dll:0x11700b8
extern IHapticsEventDispatcher* g_pHapticsEventDispatcher; // src: client.dll:0x118f6e0
extern void* g_pHapticsEventIdA;                           // src: client.dll:0x118d8f0
extern void* g_pHapticsEventIdB;                           // src: client.dll:0x118d8e8

#include "tier1/utlvector.h"

struct CUtlStringToken;                 // tier1_containers.h
struct CVRHapticEffectDesc;             // client_engine_concommands.h
class CUserMessageHapticsManagerPulse;  // usermessages.proto
class CUserMessageHapticsManagerEffect; // usermessages.proto

class CControllerHapticsManager {
public:
    void SetHapticsEnabled(bool bEnabled); // src: client.dll:0x838eb0
    void StopAllEffects();                 // src: client.dll:0x83b170

    void Init();     // src: client.dll:0x838400
    void Shutdown(); // src: client.dll:0x838490

    // Plays a pulse on one device. src: client.dll:0x83acd0; guess: name; the argument order is the one 0x83a410 fills from the message
    void PlayPulse(int32_t nHand, float flDuration, float flFrequency, float flAmplitude);

    // The effect with this name hash; warns when there is none. guess: name; expanded in 0x83a440 and 0x83acd0
    CVRHapticEffectDesc* FindEffect(CUtlStringToken name) const;
    void PlayHapticEffect(int32_t nHand, CVRHapticEffectDesc* pEffect, float flScale); // src: client.dll:0x83a2b0; str "CControllerHapticsManager::PlayHapticEffect"

    // Handlers of the two user messages registered by Init. guess: names
    static bool OnPulseMessage(CControllerHapticsManager* pManager, const CUserMessageHapticsManagerPulse& msg);   // src: client.dll:0x83a410
    static bool OnEffectMessage(CControllerHapticsManager* pManager, const CUserMessageHapticsManagerEffect& msg); // src: client.dll:0x83a440

    // One pulse on an OpenVR action. src: client.dll:0x838d60; str "CControllerHapticsManager::TriggerHapticVibrationAction"
    void TriggerHapticVibrationAction(uint64_t action, float fStartSecondsFromNow, float flDuration, float flFrequency, float flAmplitude,
                                      uint64_t ulRestrictToDevice); // the start time is not read: the device gets 0

    void* m_pVTable;             // +0x00 vtable client.dll:0xe86c68, not declared yet
    uint64_t m_nUnk08;           // +0x08 not read yet
    uint64_t m_nUnk10;           // +0x10 not read yet
    CUtlVector<CVRHapticEffectDesc*> m_vecEffects; // +0x18 (the object 0x10bdb18 of client_engine_concommands.h)
};
static_assert(offsetof(CControllerHapticsManager, m_vecEffects) == 0x18, "CControllerHapticsManager::m_vecEffects");

extern CControllerHapticsManager g_ControllerHapticsManager; // src: client.dll:0x10bdb00; guess: name
