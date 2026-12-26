#pragma once
// src: disasm server.dll / client.dll CChoreoEvent, CChoreoEventRamp & CFlexAnimationTrack operations:
//      0xb058c0/0xa39ef0 (94 B), 0xb05830/0xa39e60 (55 B, exact-refs),
//      0xb03cb0/0xa38ac0 (68 B, exact-refs), 0xb040b0/0xa38d90 (94 B),
//      0xb031f0/0xa380b0 (93 B), 0xb051e0/0xa398c0 (102 B),
//      0xb05250/0xa39930 (129 B);
//      reuses frozen flex_animation_track.h & server_entities.h (CUtlStringOwned, CUtlVectorRaw, IChoreoEventCallback) read-only.
// Canonical Source 2 choreography event & flex-track curve operations header.

#include <stddef.h>
#include <stdint.h>

#include "source2/flex_animation_track.h"
#include "source2/server_entities.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2);

struct ChoreoEventNameEntry_t {
    int32_t m_nType;       // +0x00
    int32_t m_nReserved04; // +0x04
    const char* m_pszName; // +0x08
    const char* m_pszDesc; // +0x10
};
static_assert(sizeof(ChoreoEventNameEntry_t) == 0x18, "ChoreoEventNameEntry_t size");

extern ChoreoEventNameEntry_t g_ChoreoEventNameTable[20]; // src: server.dll:0x1116240, client.dll:0x106a140

int32_t ChoreoEventNameToType(const char* pszName);

class IChoreoPrimaryBase {
public:
    virtual void Pb0();
    uint64_t m_nPrimaryData; // +0x08
};

class IChoreoTimingSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual float GetDuration(); // slot 2 (+0x10)
};

struct ChoreoRampOwner_t : public IChoreoPrimaryBase, public IChoreoTimingSource {
    void* m_pSceneOwner;     // +0x18
    void* m_pActorOwner;     // +0x20
    const char* m_pszName;   // +0x28
    const char* m_pszParam1; // +0x30
    const char* m_pszParam2; // +0x38
    const char* m_pszParam3; // +0x40
    float m_flStartTime;     // +0x48
};
static_assert(offsetof(ChoreoRampOwner_t, m_flStartTime) == 0x48, "ChoreoRampOwner_t::m_flStartTime offset");

class CChoreoEventRamp {
public:
    float GetAbsoluteTime() const;

    const char* m_pszTagName;    // +0x00
    float m_flRelativeTime;      // +0x08
    uint32_t m_nRampPad0c;       // +0x0c
    ChoreoRampOwner_t* m_pOwner; // +0x10
};
static_assert(offsetof(CChoreoEventRamp, m_flRelativeTime) == 0x08, "CChoreoEventRamp::m_flRelativeTime offset");
static_assert(offsetof(CChoreoEventRamp, m_pOwner) == 0x10, "CChoreoEventRamp::m_pOwner offset");

struct ChoreoCurveEdge_t {
    float m_flTime;      // +0x00
    float m_flZeroValue; // +0x04
    int16_t m_nType;     // +0x08
    uint16_t m_nPad0a;   // +0x0a
    bool m_bActive;      // +0x0c
};
static_assert(offsetof(ChoreoCurveEdge_t, m_flZeroValue) == 0x04, "ChoreoCurveEdge_t::m_flZeroValue offset");
static_assert(offsetof(ChoreoCurveEdge_t, m_nType) == 0x08, "ChoreoCurveEdge_t::m_nType offset");
static_assert(offsetof(ChoreoCurveEdge_t, m_bActive) == 0x0c, "ChoreoCurveEdge_t::m_bActive offset");

ChoreoCurveEdge_t* FlexTrackCurve_GetEdge(CFlexTrackCurveData* pCurve, int32_t nEdgeIndex); // src: server.dll:0xb10120

class CFlexAnimationTrackCurveOps : public CFlexAnimationTrack {
public:
    void SetCurveActive(bool bRightEdge, bool bActive);
    void SetCurveParams(bool bRightEdge, int32_t nType, float flZeroValue);
};
static_assert(sizeof(CFlexAnimationTrackCurveOps) == sizeof(CFlexAnimationTrack), "CFlexAnimationTrackCurveOps size");

class CChoreoEventController;

class ChoreoIntensityRamp_t {
public:
    virtual ~ChoreoIntensityRamp_t();
    float GetIntensity(float flTime) const; // src: server.dll:0xb10160

    int32_t m_nSampleCount; // +0x08
    uint32_t m_nRampPad0c;  // +0x0c
    void* m_pSampleMemory;  // +0x10
    uint64_t m_nRampAlloc;  // +0x18
};
static_assert(sizeof(ChoreoIntensityRamp_t) == 0x20, "ChoreoIntensityRamp_t size");

class ChoreoSceneRampHost_t {
public:
    virtual ~ChoreoSceneRampHost_t();
    CChoreoEventController* FindEventById(int nEventId) const; // guess: name. src: server.dll:0xb068d0

    float SnapTime(float flTime); // public SDK name. src: server.dll:0xb081b0
    CChoreoEventController* AllocEvent(); // public SDK name. src: server.dll:0xb06020

    // This is CChoreoScene of choreo_scene.h seen from the event; same members, same offsets.
    CUtlVector<CChoreoEventController*> m_Events; // +0x08..+0x20 src: server.dll:0xb06020, 0xb068d0
    CUtlVectorRaw m_Actors;                  // +0x20..+0x38
    CUtlVectorRaw m_Channels;                // +0x38..+0x50
    CUtlVectorRaw m_ResumeConditions;        // +0x50..+0x68
    CUtlVectorRaw m_ActiveResumeConditions;  // +0x68..+0x80
    CUtlVectorRaw m_PauseEvents;             // +0x80..+0x98
    float m_flCurrentTime;                   // +0x98
    float m_flStartTime;                     // +0x9c
    float m_flEndTime;                       // +0xa0
    float m_flEarliestTime;                  // +0xa4
    float m_flLatestTime;                    // +0xa8
    int m_nActiveEvents;                     // +0xac
    float m_flUnreferencedB0;                // +0xb0
    float m_flSoundSystemLatency;            // +0xb4
    float m_flLastActiveTime;                // +0xb8
    void (*m_pfnPrint)(const char* pszText); // +0xc0
    void* m_pIChoreoEventCallback;           // +0xc8
    int m_nLoggingChannel;                   // +0xd0
    const char* m_pszFileName;               // +0xd8
    const char* m_pszMapname;                // +0xe0
    ChoreoIntensityRamp_t m_Ramp;    // +0xe8
};
static_assert(offsetof(ChoreoSceneRampHost_t, m_Ramp) == 0xe8, "ChoreoSceneRampHost_t::m_Ramp offset");

class CChoreoEventController;

// guess: only the name is known
class CChoreoActor {
public:
    const char* GetName() const; // src: server.dll:0xb03d50
};
class CChoreoChannel {
public:
    const char* GetName() const; // src: server.dll:0x29dfe0
};

struct ChoreoEventTag_t {
    CUtlStringOwned m_Name;           // +0x00
    float m_flFraction;               // +0x08
    uint32_t m_nTagPad0c;             // +0x0c
    CChoreoEventController* m_pOwner; // +0x10
};
static_assert(sizeof(ChoreoEventTag_t) == 0x18, "ChoreoEventTag_t size");

// src: public SDK choreoevent.h CEventRelativeTag; server.dll:0xb03250 (constructor inlined)
class CEventRelativeTag {
public:
    CEventRelativeTag(CChoreoEventController* pOwner, const char* pszTagName, float flPercentage);
    CEventRelativeTag(const CEventRelativeTag& src);
    float GetPercentage() const { return m_flPercentage; }

protected:
    CUtlString m_Name;                // +0x00
    float m_flPercentage;             // +0x08
    CChoreoEventController* m_pOwner; // +0x10
};
static_assert(sizeof(CEventRelativeTag) == 0x18, "CEventRelativeTag size");

// src: public SDK choreoevent.h CFlexTimingTag; server.dll:0xb03250
class CFlexTimingTag : public CEventRelativeTag {
public:
    CFlexTimingTag(CChoreoEventController* pOwner, const char* pszTagName, float flPercentage, bool bLocked);
    CFlexTimingTag(const CFlexTimingTag& src);

protected:
    bool m_bLocked; // +0x18
};
static_assert(sizeof(CFlexTimingTag) == 0x20, "CFlexTimingTag size");

// src: public SDK choreoevent.h CEventAbsoluteTag; server.dll:0xb02ed0
class CEventAbsoluteTag {
public:
    CEventAbsoluteTag(CChoreoEventController* pOwner, const char* pszTagName, float flPercentage);
    CEventAbsoluteTag(const CEventAbsoluteTag& src);
    const char* GetName() const { return m_Name.Get(); } // public SDK name
    float GetPercentage() const { return m_flPercentage; }
    void SetPercentage(float flPercentage) { m_flPercentage = flPercentage; }

protected:
    CUtlString m_Name;                // +0x00
    float m_flPercentage;             // +0x08
    bool m_bLocked : 1;               // +0x0c
    bool m_bLinear : 1;
    bool m_bEntry : 1;
    bool m_bExit : 1;
    CChoreoEventController* m_pOwner; // +0x10
};
static_assert(sizeof(CEventAbsoluteTag) == 0x18, "CEventAbsoluteTag size");

void ChoreoTagVector_AddToTail(CUtlVectorRaw* pVec, const ChoreoEventTag_t& tag); // src: server.dll:0xb035b0

// The interface IChoreoEventCallback with the event and scene types of this header.
class IChoreoEventDispatch {
public:
    virtual void OnEventStart(float flCurrentTime, void* pScene, CChoreoEventController* pEvent) = 0; // slot 0 (+0x00)
    virtual void OnEventStop(float flCurrentTime, void* pScene, CChoreoEventController* pEvent); // slot 1 (+0x08)
};

class CChoreoEventController : public IChoreoPrimaryBase, public IChoreoTimingSource {
public:
    enum AbsoluteTagType_t { // public SDK ABSOLUTETAGTYPE
        PLAYBACK = 0,
        ORIGINAL,
        NUM_ABS_TAG_TYPES
    };
    enum EventType_t { // public SDK EVENTTYPE
        EXPRESSION = 2,
        GESTURE = 6,
        NUM_TYPES = 20
    };

    explicit CChoreoEventController(ChoreoSceneRampHost_t* pScene); // src: server.dll:0xb02550

    void DispatchStop(IChoreoEventDispatch* pCallback, void* pScene, float flCurrentTime);
    void AddTag(const char* pszName, float flFraction);
    float GetIntensity(float flTime) const;
    // public SDK AddAbsoluteTag. src: server.dll:0xb02ed0, client.dll:0xa37d90
    void AddAbsoluteTag(AbsoluteTagType_t nType, const char* pszTagName, float flPercentage);
    // public SDK AddTimingTag. src: server.dll:0xb03250, client.dll:0xa38110
    void AddTimingTag(const char* pszTagName, float flPercentage, bool bLocked);
    CUtlString GetDescription() const; // public SDK name. src: server.dll:0xb03dc0
    // public SDK name. src: server.dll:0xb04fc0
    void RescaleGestureTimes(float flNewStart, float flNewEnd, bool bMaintainAbsoluteTagPositions);
    void AppendRelatedEvents(CUtlVector<CChoreoEventController*>& vecEvents) const; // guess: name. src: server.dll:0xb03f60
    static const char* NameForType(int nType);                                      // public SDK name
    CFlexAnimationTrack* AddTrack(const char* pszControllerName); // public SDK name. src: server.dll:0xb037f0
    CEventAbsoluteTag* FindAbsoluteTag(AbsoluteTagType_t nType, const char* pszTagName); // public SDK name. src: server.dll:0xb03b10
    // public SDK names. src: server.dll:0xb056d0, 0xb05780
    void SetUsingRelativeTag(bool bUsesTag, const char* pszTagName = nullptr, const char* pszWavName = nullptr);
    void SnapTimes();
    bool IsFixedLength() const { return m_bFixedLength; }
    float SnapTime(float flTime);
    bool HasEndTime() const { return m_flEndTime != -1.0f; } // public SDK
    void OffsetTime(float flDelta);   // public SDK name; the child events move too. src: server.dll:0xb04ba0
    void SetEndTime(float flEndTime); // public SDK name. src: server.dll:0xb052e0
    void OnEndTimeChanged();          // public SDK name
    int GetNumFlexAnimationTracks() const { return m_FlexAnimationTracks.Count(); } // public SDK name
    CFlexAnimationTrack* GetFlexAnimationTrack(int nIndex);                         // public SDK name
    void RemoveFlexAnimationTrack(int nIndex);                                      // public SDK name
    void RemoveAllTracks(); // public SDK name. src: server.dll:0xb04e40, client.dll:0xa39520
    int GetEventId() const;           // guess: name. src: server.dll:0xb04080
    void ClearParentEvent();          // guess: name. src: server.dll:0xb04ed0
    bool PreventTagOverlap(); // public SDK name. src: server.dll:0xb04c30, client.dll:0xa39310

    uint8_t m_nEventType;              // +0x18
    uint8_t m_nEventMode;              // +0x19
    uint16_t m_nEventFlags1a;          // +0x1a
    uint32_t m_nEventFlags1c;          // +0x1c
    CUtlString m_Name;                 // +0x20 src: server.dll:0xb03dc0
    CUtlString m_Parameters;           // +0x28
    CUtlString m_Parameters2;          // +0x30
    CUtlString m_Parameters3;          // +0x38
    int m_nParentEventId;              // +0x40 guess: name; 0 = none. src: server.dll:0xb04ed0
    int m_nEventId;                    // +0x44 guess: name. src: server.dll:0xb04080
    float m_flStartTime;               // +0x48
    float m_flEndTime;                 // +0x4c
    float m_flDuration;                // +0x50
    float m_flPitch;                   // +0x54
    float m_flYaw;                     // +0x58
    float m_flDistToTarget;            // +0x5c
    ChoreoIntensityRamp_t m_Ramp;      // +0x60..+0x80
    CUtlVectorRaw m_RelativeTags;      // +0x80..+0x98
    uint64_t m_nReserved098;           // +0x98
    uint64_t m_nReserved0a0;           // +0xa0
    CUtlString m_TagName;              // +0xa8 public SDK name. src: server.dll:0xb056d0
    CUtlString m_TagWavName;           // +0xb0 public SDK name. src: server.dll:0xb056d0
    CChoreoActor* m_pActor;            // +0xb8 src: server.dll:0xb03dc0
    CChoreoChannel* m_pChannel;        // +0xc0
    CUtlVectorRaw m_Tags;              // +0xc8..+0xe0
    CUtlVector<CFlexTimingTag> m_TimingTags; // +0xe0..+0xf8
    CUtlVector<CEventAbsoluteTag> m_AbsoluteTags[NUM_ABS_TAG_TYPES]; // +0xf8..+0x128
    CUtlVector<CFlexAnimationTrack*> m_FlexAnimationTracks; // +0x128..+0x140 public SDK name
    CUtlVectorRaw m_LoopMeta;          // +0x140..+0x158
    ChoreoSceneRampHost_t* m_pScene;   // +0x158
    void* m_pReserved160;              // +0x160
    void* m_pReserved168;              // +0x168
    void* m_pSubScene;                 // +0x170
    void* m_pEventRelative;            // +0x178
    const char* m_pszAltName;          // +0x180
    const char* m_pszTagName;          // +0x188
    const char* m_pszTagWavName;       // +0x190
    CUtlVector<CChoreoEventController*> m_RelatedEvents; // +0x198..+0x1b0 guess: name
    uint64_t m_nReserved1b0;           // +0x1b0
    CUtlVector<CChoreoEventController*> m_ChildEvents; // +0x1b8..+0x1d0 guess: name; events whose parent is this one. src: server.dll:0xb04ed0
    int32_t m_nLoopCount;              // +0x1d0
    int32_t m_nNumLoopsRemaining;      // +0x1d4
    float m_flCloseCaptionDuration;    // +0x1d8
    int32_t m_nCloseCaptionType;       // +0x1dc
    union {
        int8_t m_nStateFlags;          // +0x1e0
        struct {                       // public SDK names
            bool m_bFixedLength : 1;     // src: server.dll:0xb05780
            bool m_bResumeCondition : 1; // guess: from the SDK order
            bool m_bUsesTag : 1;         // src: server.dll:0xb056d0
        };
    };
};
static_assert(offsetof(CChoreoEventController, m_flStartTime) == 0x48, "m_flStartTime offset");
static_assert(offsetof(CChoreoEventController, m_Ramp) == 0x60, "m_Ramp offset");
static_assert(offsetof(CChoreoEventController, m_Tags) == 0xc8, "m_Tags offset");
static_assert(offsetof(CChoreoEventController, m_pScene) == 0x158, "m_pScene offset");
static_assert(sizeof(CChoreoEventController) == 0x1e8, "CChoreoEventController size"); // src: server.dll:0xb06033
static_assert(offsetof(CChoreoEventController, m_nStateFlags) == 0x1e0, "m_nStateFlags offset");
