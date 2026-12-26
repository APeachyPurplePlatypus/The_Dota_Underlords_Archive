#pragma once
// src: RTTI & datamap (CDynamicProp, CFuncBrush, CSoundEventEntity, CSoundOpvarSetEntity,
//                      CInfoGameEventProxy, CEnvMicrophone, CBaseEntity input handlers in server.dll);
//      schema (work/schemas/server.dll.json: CSoundOpvarSetEntity 0x488 [9 fields],
//              CInfoGameEventProxy 0x450 [2 fields], CEnvMicrophone 0x600 [17 fields],
//              CSoundEventEntity 0x4f0, CDynamicProp 0xaf8, CFuncBrush 0x658);
//      str ("%d");
//      reads server_fog.h, server_devtest.h, server_func_brush.h, server_sound_event_entity.h read-only.
// Standalone Source 2 server entity Input* symbol & message handlers header.

#include <stddef.h>
#include <stdint.h>

#include "server_fog.h"
#include "server_devtest.h"
#include "server_func_brush.h"
#include "server_sound_event_entity.h"
#include "server_lerpdata.h" // SndOpEventGuid_t

// src: server.dll:0xb299e0 (game string pool: SDK AllocPooledString; the CUtlSymbolLarge result comes back through the
//      hidden pointer in rcx, the string is in rdx)
CUtlSymbolLarge AllocPooledString(const char* pszValue);

namespace ServerEntityInputDetail {

extern char g_szInputVariantScratch[512]; // src: server.dll:0x125e370

void EntityInputForwardTargetA(CBaseEntity* pSelf, const char* pszSymbol);// src: server.dll:0x09ed80
void EntityInputForwardTargetB(CBaseEntity* pSelf, const char* pszSymbol);// src: server.dll:0x09f0c0
void EnvMicrophoneUpdateSpeaker(CBaseEntity* pSelf);                      // src: server.dll:0x830a80

} // namespace ServerEntityInputDetail

// ---- 1. CDynamicPropInputOps (inherits frozen CDynamicProp in server_devtest.h) ----
class CDynamicPropInputOps : public CDynamicProp {
public:
    void InputSetDefaultAnimation(inputdata_t& inputdata); // server.dll:0x7075e0 (114 B)
    void InputStopGlowing(inputdata_t& inputdata);         // server.dll:0x707580 (CPhysicsProp's input table names the same body)
    void InputSetGlowOverride(inputdata_t& inputdata);     // server.dll:0x71b7b0
    void InputSetGlowRange(inputdata_t& inputdata);        // server.dll:0x71b830
};

// ---- 2. CFuncBrushInputOps (inherits frozen CFuncBrushBase in server_func_brush.h) ----
class CFuncBrushInputOps : public CFuncBrushBase {
public:
    void InputSetExcludedClass(inputdata_t& inputdata); // server.dll:0x8937e0 (114 B)
};

// ---- 3. CSoundEventEntityInputOps (inherits frozen CSoundEventEntity in server_sound_event_entity.h) ----
class CSoundEventEntityInputOps : public CSoundEventEntity {
public:
    void InputSetAttachmentName(inputdata_t& inputdata); // server.dll:0x93e660 (114 B)
    void InputSetSourceEntity(inputdata_t& inputdata);   // server.dll:0x95b230
};

// ---- 4. CSoundOpvarSetEntityOps (schema server.dll.json: sizeof 0x488, base CBaseEntity 0x440) ----
class CSoundOpvarSetEntityOps : public CBaseEntity {
public:
    void InputSetStackName(inputdata_t& inputdata);    // server.dll:0x94ccc0 (114 B)
    void InputSetOperatorName(inputdata_t& inputdata); // server.dll:0x94cd40 (114 B)
    void InputSetOpvarName(inputdata_t& inputdata);    // server.dll:0x93e5e0 (114 B)

    void InputSetEventGuid(inputdata_t& inputdata);           // server.dll:0x94cc50
    void InputChangeOpvarValue(inputdata_t& inputdata);       // server.dll:0x94d110
    void InputChangeOpvarValueAndSet(inputdata_t& inputdata); // server.dll:0x94d1d0
    void SetOpvar(); // src: server.dll:0x94ce00 (InputSetOpvar tail-jumps to it); guess: name

    SndOpEventGuid_t m_nGUID;           // +0x440 (schema)
    CUtlSymbolLarge m_iszStackName;     // +0x448 (schema)
    CUtlSymbolLarge m_iszOperatorName;  // +0x450 (schema)
    CUtlSymbolLarge m_iszOpvarName;     // +0x458 (schema)
    int32_t m_nOpvarType;               // +0x460 (schema)
    int32_t m_nOpvarIndex;              // +0x464 (schema)
    float m_flOpvarValue;               // +0x468 (schema)
    CUtlSymbolLarge m_OpvarValueString; // +0x470 (schema)
    bool m_bSetOnSpawn;                 // +0x478 (schema)
    float m_flLastOpvarValue;           // +0x47c
    CUtlSymbolLarge m_iszLastOpvar;     // +0x480
};
static_assert(offsetof(CSoundOpvarSetEntityOps, m_iszStackName) == 0x448, "m_iszStackName");
static_assert(offsetof(CSoundOpvarSetEntityOps, m_iszOperatorName) == 0x450, "m_iszOperatorName");
static_assert(offsetof(CSoundOpvarSetEntityOps, m_iszOpvarName) == 0x458, "m_iszOpvarName");
static_assert(sizeof(CSoundOpvarSetEntityOps) == 0x488, "CSoundOpvarSetEntityOps size");

// ---- 5. CInfoGameEventProxyOps (schema server.dll.json: sizeof 0x450, 2 fields, base CBaseEntity 0x440) ----
class CInfoGameEventProxyOps : public CBaseEntity {
public:
    void InputSetEventName(inputdata_t& inputdata); // server.dll:0x8625d0 (114 B)

    CUtlSymbolLarge m_iszEventName; // +0x440 (schema)
    float m_flRange;                // +0x448 (schema)
};
static_assert(offsetof(CInfoGameEventProxyOps, m_iszEventName) == 0x440, "m_iszEventName");
static_assert(sizeof(CInfoGameEventProxyOps) == 0x450, "CInfoGameEventProxyOps size");

// ---- 6. CEnvMicrophoneOps (schema server.dll.json: sizeof 0x600, 17 fields, base CBaseEntity 0x440) ----
class CEnvMicrophoneOps : public CBaseEntity {
public:
    void InputSetSpeakerName(inputdata_t& inputdata); // server.dll:0x830e60 (132 B)

    bool m_bDisabled;                 // +0x440 (schema)
    CBaseHandle m_hMeasureTarget;     // +0x444 (schema)
    int32_t m_nSoundMask;             // +0x448 (schema)
    float m_flSensitivity;            // +0x44c (schema)
    float m_flSmoothFactor;           // +0x450 (schema)
    float m_flMaxRange;               // +0x454 (schema)
    CUtlSymbolLarge m_iszSpeakerName; // +0x458 (schema)
    CBaseHandle m_hSpeaker;           // +0x460 (schema)
    bool m_bAvoidFeedback;            // +0x464 (schema)
    int32_t m_iSpeakerDSPPreset;      // +0x468 (schema)
    CUtlSymbolLarge m_iszListenFilter;// +0x470 (schema)
    CBaseHandle m_hListenFilter;      // +0x478 (schema)
    CEntityOutput m_SoundLevel;       // +0x480 (schema)
    CEntityOutput m_OnRoutedSound;    // +0x4a8 (schema)
    CEntityOutput m_OnHeardSound;     // +0x4d0 (schema)
    char m_szLastSound[256];          // +0x4f8 (schema)
    int32_t m_iLastRoutedFrame;       // +0x5f8 (schema)
};
static_assert(offsetof(CEnvMicrophoneOps, m_iszSpeakerName) == 0x458, "m_iszSpeakerName");
static_assert(offsetof(CEnvMicrophoneOps, m_hSpeaker) == 0x460, "m_hSpeaker");
static_assert(offsetof(CEnvMicrophoneOps, m_SoundLevel) == 0x480, "m_SoundLevel");
static_assert(offsetof(CEnvMicrophoneOps, m_szLastSound) == 0x4f8, "m_szLastSound");
static_assert(offsetof(CEnvMicrophoneOps, m_iLastRoutedFrame) == 0x5f8, "m_iLastRoutedFrame");
static_assert(sizeof(CEnvMicrophoneOps) == 0x600, "CEnvMicrophoneOps size");

// ---- 7. CEntitySymbolInputOps (base CBaseEntity in server_entities.h) ----
class CEntitySymbolInputOps : public CBaseEntity {
public:
    void InputForwardPooledNameA(inputdata_t& inputdata); // server.dll:0x09ec60 (138 B)
    void InputForwardPooledNameB(inputdata_t& inputdata); // server.dll:0x09ecf0 (138 B)
};
