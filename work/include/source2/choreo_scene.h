#pragma once
// src: RTTI (.?AVCChoreoScene@@ : .?AVICurveDataAccessor@@, client.dll & server.dll); constructor client.dll:0xa39f50,
//      destructor client.dll:0xa3a0f0, scalar deleting destructor client.dll:0xa3a3f0 (frees 0x180 bytes = sizeof).
// Member names follow the public Source SDK choreoscene.h; offsets are read from the functions cited at each member.
// Members marked "guess" have a proven offset and width but no proven name.

#include <stddef.h>
#include <stdint.h>

#include "curve_data_accessor.h"
#include "tier1/bitvec.h"
#include "tier1/utldict.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class CChoreoActor;
class CChoreoChannel;
class CChoreoScene;
class IChoreoEventCallback;
struct SndOpEventGuid_t; // source2/snd_op_event_guid.h

// src: RTTI .?AVCChoreoObjectBase@@, first base of the event, actor and channel (server.dll vtables 0xc6a2d0, 0xc6a508,
//      0xc6a528: three slots, then the destructor of the event only)
class CChoreoObjectBase {
public:
    CChoreoObjectBase() : m_nUniqueId(0) {} // src: the constructors clear it before they store their own vtable (server.dll:0xb08cc0)
    virtual bool ObjectSlot0(); // guess: only trivial bodies are known (slots 0..2)
    virtual bool ObjectSlot1();
    virtual bool ObjectSlot2();

protected:
    int64_t m_nUniqueId; // +0x08 guess: name; the constructors of actor and channel count server.dll:0x1116450 up
};

class CChoreoEvent : public CChoreoObjectBase {
public:
    enum EVENTTYPE { // public SDK choreoevent.h
        // src: str - event names indexed by server.dll:0xb04b80
        EXPRESSION = 2,
        LOOKAT = 3,
        MOVETO = 4,
        SPEAK = 5,
        GESTURE = 6,
        SEQUENCE = 7,
        FACE = 8,
        FLEXANIMATION = 10,
        SUBSCENE = 11,
        INTERRUPT = 13,
        PERMITRESPONSES = 15,
        GENERIC = 16,
        ANIMGRAPHCONTROLLER = 19,
        NUM_TYPES = 20
    };

    enum CLOSECAPTION { // public SDK choreoevent.h
        CC_MASTER = 0,
        CC_SLAVE = 1,
        CC_DISABLED = 2
    };

    virtual ~CChoreoEvent(); // src: server.dll:0xb02da0 (slot 3)

    bool HasEndTime() const;    // src: client.dll:0xa391b0, public SDK (m_flEndTime != -1.0f)
    float GetEndTime() const;   // src: client.dll:0xa38d50, public SDK
    float GetStartTime() const; // src: client.dll:0x29eaf0, public SDK

    // public SDK names; members read by the bodies: event type +0x18, actor +0xb8, channel +0xc0, flags +0x1e0
    CUtlString GetDescription() const;         // src: server.dll:0xb03dc0, public SDK name
    static const char* NameForType(int type);  // src: server.dll:0xb04b80, public SDK name
    EVENTTYPE GetType() const;                 // src: server.dll:0x717d70
    float GetIntensity(float flSceneTime) const; // src: server.dll:0xb040b0
    const SndOpEventGuid_t& GetSoundEventGuid() const; // src: server.dll:0xb04a40 (+0x150); guess: name
    bool IsSoundVolumeUpdated() const;         // src: server.dll:0xb04a90 (bit 0 of +0x1e2); guess: name
    CChoreoScene* GetSubScene();               // src: server.dll:0xb04a60 (+0x140)
    bool GetActive() const;                    // src: server.dll:0xb03d00
    CChoreoActor* GetActor() const;            // src: server.dll:0xb03d10
    CChoreoChannel* GetChannel() const;        // src: server.dll:0xb03d20
    bool IsProcessing() const;                 // src: server.dll:0xb04ae0
    bool IsResumeCondition() const;            // src: server.dll:0xb04af0
    const char* GetName() const;               // src: server.dll:0xb04320 (string +0x20)
    CLOSECAPTION GetCloseCaptionType() const;  // src: server.dll:0x717d80 (byte +0x19)
    bool GetPlaybackCloseCaptionToken(CUtlString& strToken) const; // src: server.dll:0xb04930; public SDK name, there with a buffer
    void SetSubScene(CChoreoScene* pScene);    // src: server.dll:0xb055f0 (+0x140)
    void AddEventDependency(CChoreoEvent* pOther); // src: server.dll:0xb03180
    void SetType(EVENTTYPE type);                  // src: server.dll:0xb05690
    void SetName(const char* pszName);             // src: server.dll:0xb054c0
    void SetParameters(const char* pszParameters); // src: server.dll:0xb05540
    void SetStartTime(float flStartTime);          // src: server.dll:0xb055d0
    void SetUsingRelativeTag(bool bUsing, const char* pszTagName = nullptr, const char* pszWavName = nullptr); // src: server.dll:0xb056d0
    void SetEndTime(float flEndTime);              // src: server.dll:0xb052e0
    void SnapTimes();                              // src: server.dll:0xb05780
    void SetChannel(CChoreoChannel* pChannel);     // src: server.dll:0xb05160
    void SetActor(CChoreoActor* pActor);           // src: server.dll:0xb05150
    const char* GetParameters() const;             // src: server.dll:0xb048f0
    bool CheckProcessing(IChoreoEventCallback* pCallback, CChoreoScene* pScene, float flTime); // src: server.dll:0xb03a40
    void AppendRelatedEvents(CUtlVector<CChoreoEvent*>& vecEvents) const; // guess: name. src: server.dll:0xb03f60
    // guess: name. src: server.dll:0xb05810
    void DispatchStop(IChoreoEventCallback* pCallback, CChoreoScene* pScene, float flCurrentTime);
};

// src: RTTI .?AVCChoreoChannel@@; deleted with size 0x40 (server.dll:0xb07540)
class CChoreoChannel : public CChoreoObjectBase {
public:
    explicit CChoreoChannel(const char* pszName = nullptr); // src: server.dll:0xb08cc0

    // public SDK names
    int GetNumEvents() const;              // src: server.dll:0x9d7af0
    CChoreoEvent* GetEvent(int nEvent) const; // src: server.dll:0xb06860
    bool GetActive() const;                // src: server.dll:0x92d3b0
    void SetName(const char* pszName);     // src: server.dll:0xb08ca0
    void SetActive(bool bActive);          // src: server.dll:0xb0a6c0 (writes +0x38)
    void SetActor(CChoreoActor* pActor);   // src: server.dll:0xb0a6d0
    void AddEvent(CChoreoEvent* pEvent);   // src: server.dll:0xb08ba0 (one body with CChoreoActor::AddChannel)
    void ReconcileGestureTimes();          // src: server.dll:0xb0a180
    void ReconcileCloseCaption();          // src: server.dll:0xb09860

private:
    CChoreoActor* m_pActor;           // +0x10 public SDK name, guess: position; the destructor does not touch it
    CUtlString m_Name;                // +0x18 src: server.dll:0x29dfe0
    CUtlVector<CChoreoEvent*> m_Events; // +0x20
    bool m_bActive;                   // +0x38
    bool m_bMarkedForSave;            // +0x39 public SDK name (choreochannel.h MarkForSave), guess: position; the constructor clears it
};
static_assert(sizeof(CChoreoChannel) == 0x40, "CChoreoChannel size");

// src: RTTI .?AVCChoreoActor@@; deleted with size 0x48 (server.dll:0xb07540)
class CChoreoActor : public CChoreoObjectBase {
public:
    explicit CChoreoActor(CChoreoScene* pScene); // src: server.dll:0xb08b50 (the argument is not used), guess: its type

    // public SDK names
    const char* GetName() const;                 // src: server.dll:0xb03d50
    int GetNumChannels() const;                  // src: server.dll:0x9d7af0
    CChoreoChannel* GetChannel(int nChannel) const; // src: server.dll:0xb06860
    bool GetActive() const;                      // src: server.dll:0xb08c90
    int FindChannelIndex(CChoreoChannel* pChannel) const; // src: server.dll:0xb06790
    void SetName(const char* pszName);           // src: server.dll:0xb08cb0
    void SetFacePoserModelName(const char* pszModelName); // src: server.dll:0xb08ca0 (same body as CChoreoChannel::SetName); str "faceposermodel" in the text loader
    void SetActive(bool bActive);                // src: server.dll:0x84bff0
    void AddChannel(CChoreoChannel* pChannel);   // src: server.dll:0xb08ba0

private:
    CUtlString m_Name;                  // +0x10 src: server.dll:0xb03d50
    CUtlString m_String18;              // +0x18 the face poser model name (SetFacePoserModelName)
    CUtlVector<CChoreoChannel*> m_Channels; // +0x20
    uint64_t m_nUnreferenced38;         // +0x38 guess: use not known
    bool m_bActive;                     // +0x40
};
static_assert(sizeof(CChoreoActor) == 0x48, "CChoreoActor size");

struct CExpressionSample; // public SDK expressionsample.h
struct BezierTangents_t;  // choreo_curve_sample.h
struct CurveSample_t;     // choreo_curve_sample.h

// src: public SDK expressionsample.h EdgeInfo_t (Source 2 member order from client.dll:0xa3a01f..0xa3a072)
struct CurveEdgeInfo_t {
    float m_flTime;    // +0x00 guess
    float m_flZeroPos; // +0x04
    unsigned short m_CurveType; // +0x08 (every access is 16 bits wide: writes server.dll:0xb05291, 0xb0e662, 0xb0e709; reads 0xb0fa1b, 0xb0fa92, 0xb0ff0d, 0xb0ffb9)
    unsigned short m_nUnk0a;    // +0x0a guess: no access found; m_bActive is read at +0x0c (server.dll:0xb0415b)
    bool m_bActive;             // +0x0c
};
static_assert(offsetof(CurveEdgeInfo_t, m_bActive) == 0x0c, "CurveEdgeInfo_t::m_bActive offset");
static_assert(sizeof(CurveEdgeInfo_t) == 0x10, "CurveEdgeInfo_t size");

// src: public SDK choreoevent.h CCurveData, embedded at CChoreoScene +0xe8 (client.dll:0xa3a002..0xa3a079)
class CCurveData {
public:
    ~CCurveData() { Clear(); }
    void Clear(); // src: guess - deletes the sample cache (client.dll:0xa44dc0, server.dll:0xb105f0)
    CurveEdgeInfo_t* GetEdgeInfo(int nEdge); // server.dll:0xb10120; guess: name
    int AddSample(const CurveSample_t& sample, const BezierTangents_t* pBezier); // server.dll:0xb0f280; guess: name
    void Resort(); // public SDK name. server.dll:0xb106a0
    void RemoveAllSamples(); // guess: name; also deletes the sample cache (server.dll:0xb0f880)

    ICurveDataAccessor* m_pAccessor;           // +0x00 guess: the constructor stores the owning scene
    CUtlVector<CExpressionSample*> m_Ramp;     // +0x08 guess: element type
    CurveEdgeInfo_t m_RampEdgeInfo[2];         // +0x20
    CUtlVector<CExpressionSample*>* m_pRampCache; // +0x40 guess: name and element type; owned 0x18-byte vector deleted by client.dll:0xa44dc0
};
static_assert(sizeof(CCurveData) == 0x48, "CCurveData size");

class CChoreoScene : public ICurveDataAccessor {
public:
    // public SDK name (game/shared/choreoscene.h); the stored type name CChoreoScene::ActiveList in NewNode (client.dll:0xa3b280)
    struct ActiveList {
        int pt; // public SDK PROCESSING_TYPE
        CChoreoEvent* e;
    };

    const char* GetCurveSourceName() const override;
    int GetLoggingChannel() const override;
    float GetDuration() override; // src: client.dll:0xa3ae90 (vtable slot 2)
    bool CurveHasEndTime() override;
    int GetDefaultCurveType() override;
    virtual ~CChoreoScene(); // slot 6
    // src: server.dll:0xb05920. guess: the second parameter (stored as the logging channel)
    CChoreoScene(IChoreoEventCallback* pCallback, int nLoggingChannel, void (*pfnPrint)(const char* pszFormat, ...));

    float FindStopTime();
    void Think(float flCurrentTime); // src: client.dll:0xa3c9a0
    bool SimulationFinished() const; // src: client.dll:0xa3c970 (public Source SDK choreoscene.h)
    void SetSubScene(bool bSubScene);  // src: server.dll:0xb07f20 (+0x176)
    bool IsSubScene() const;         // src: server.dll:0xb06d60; called out of line by server.dll:0x942fd0
    int GetNumEvents() const;                           // src: server.dll:0x742bb0
    CChoreoEvent* GetEvent(int event) const;            // src: server.dll:0xb068b0
    int GetNumActors() const;                           // src: server.dll:0x9d7af0
    CChoreoActor* GetActor(int actor) const;            // src: server.dll:0xb06860
    int FindActorIndex(CChoreoActor* actor) const;      // src: server.dll:0xb06790
    const char* GetFilename() const;                    // src: server.dll:0xb06880
    float GetTime() const;                              // src: server.dll:0xb06a00
    void SetSoundFileStartupLatency(float time);        // src: server.dll:0x437e70
    void SetBackground(bool bIsBackground);             // src: server.dll:0xb07ed0
    // public SDK names
    bool CheckEventCompletion();                        // src: server.dll:0xb06130
    bool GetPlayingSoundName(char* pchBuff, int iBuffLength); // src: server.dll:0xb06960
    bool HasUnplayedSpeech();                           // src: server.dll:0xb06a30
    bool HasEventsOfType(CChoreoEvent::EVENTTYPE type) const; // src: server.dll:0xb06a10
    void ResetSimulation(bool forward = true, float starttime = 0.0f, float endtime = 0.0f); // src: server.dll:0xb07780
    void SetTime(float t);                              // src: server.dll:0xb06d70 (named LoopToTime by its DispatchProcessLoop caller, same body)
    void SetRestoring(bool bRestoring) { m_bRestoring = bRestoring; } // inlined at server.dll:0x93beef
    void ResumeSimulation();                            // src: server.dll:0xb07b00
    void choreoprintf(int nLevel, const char* pszFormat, ...); // src: server.dll:0xb08a50
    void SetFileName(const char* pszFileName);          // src: server.dll:0xb07ee0 (string at +0xd8); public Source SDK name
    void SetOptionalFlag179(bool bValue);               // src: server.dll:0xb07ef0; guess: name
    void SetMapname(const char* pszMapname);            // src: server.dll:0xb07f00
    void SetSceneFPS(int nFPS);                         // src: server.dll:0xb07f10
    void SetUsingFrameSnap(bool bSnap);                 // src: server.dll:0xb08160
    void SetIgnorePhonemes(bool bIgnorePhonemes);       // src: server.dll:0xb06aa0
    CChoreoActor* AllocActor();                         // src: server.dll:0xb05e00
    CChoreoChannel* AllocChannel();                     // src: server.dll:0xb05f10
    CChoreoEvent* AllocEvent();                         // src: server.dll:0xb06020
    void ReconcileTags();                               // src: server.dll:0xb06ff0
    void ReconcileGestureTimes();                       // src: server.dll:0xb07220
    void SetTimeZoom(const char* pszTool, int nTimeZoom); // src: server.dll:0xb07f30
    enum PROCESSING_TYPE {
        PROCESSING_TYPE_IGNORE = 0,
        PROCESSING_TYPE_START,
        PROCESSING_TYPE_START_RESUMECONDITION,
        PROCESSING_TYPE_CONTINUE,
        PROCESSING_TYPE_STOP,
    };
    int EventThink(CChoreoEvent* e, float flFrameStartTime, float flFrameEndTime, bool bPlayingForward,
                   PROCESSING_TYPE& disposition); // src: server.dll:0xb06520
    void DeleteSceneObjects(); // src: guess - deletes all actors, channels and events, then empties the three lists (client.dll:0xa3ba40)

    CUtlVector<CChoreoEvent*> m_Events;                 // +0x008 client.dll:0xa3ae90
    CUtlVector<CChoreoActor*> m_Actors;                 // +0x020 client.dll:0xa3ba40 deletes 0x48-byte elements
    CUtlVector<CChoreoChannel*> m_Channels;             // +0x038 client.dll:0xa3ba40 deletes 0x40-byte elements
    CUtlVector<CChoreoEvent*> m_ResumeConditions;       // +0x050
    CUtlVector<CChoreoEvent*> m_ActiveResumeConditions; // +0x068 client.dll:0xa3cea2 (Think)
    CUtlVector<CChoreoEvent*> m_PauseEvents;            // +0x080 client.dll:0xa3cf7d (Think)
    float m_flCurrentTime;                              // +0x098 client.dll:0xa3c970 (SimulationFinished)
    float m_flStartTime;                                // +0x09c client.dll:0xa3c37a (ResetSimulation)
    float m_flEndTime;                                  // +0x0a0 client.dll:0xa3c389
    float m_flEarliestTime;                             // +0x0a4 client.dll:0xa3c2c6
    float m_flLatestTime;                               // +0x0a8 client.dll:0xa3c35b
    int m_nActiveEvents;                                // +0x0ac client.dll:0xa3cb17
    float m_flUnreferencedB0;                           // +0x0b0 guess: only the zero store of the constructor is known
    float m_flSoundSystemLatency;                       // +0x0b4 client.dll:0xa3c2a0 (SPEAK events only)
    float m_flLastActiveTime;                           // +0x0b8 guess: written by Think (client.dll:0xa3d0ae), cleared by ResetSimulation (0xa3c398)
    void (*m_pfnPrint)(const char* pszText);            // +0x0c0 client.dll:0xa3c691
    IChoreoEventCallback* m_pIChoreoEventCallback;      // +0x0c8 client.dll:0xa3ce42
    int m_nLoggingChannel;                              // +0x0d0 client.dll:0xa3c6ad
    CUtlString m_szFileName;                            // +0x0d8 client.dll:0xa3ae60, 0xa3c6f0
    CUtlString m_szMapname;                             // +0x0e0 client.dll:0xa3c710
    CCurveData m_SceneRamp;                             // +0x0e8
    int m_nSceneFPS;                                    // +0x130 client.dll:0xa3c720, default 60
    int m_nLastPauseEvent;                              // +0x134 default -1
    float m_flPrecomputedStopTime;                      // +0x138 client.dll:0xa3ae90, 0xa3b702
    CUtlDict<int, int> m_TimeZoomLookup;                // +0x140 client.dll:0xa3c730
    CBitVec<CChoreoEvent::NUM_TYPES> m_bitvecHasEventOfType; // +0x170 client.dll:0xa3b5d5
    bool m_bUnreferenced174;                            // +0x174 guess: only the zero store of the constructor is known
    bool m_bIgnorePhonemes;                             // +0x175 guess: setter client.dll:0xa3afd0
    bool m_bSubScene;                                   // +0x176 client.dll:0xa3abe0 (suppresses SUBSCENE events, type 11)
    bool m_bUsingFrameSnap;                             // +0x177 guess: setter client.dll:0xa3c960
    bool m_bRestoring;                                  // +0x178 public SDK name; set around DoThink at server.dll:0x93beef and 0x93bf1d
    bool m_bOptionalFlag179;                            // +0x179 guess: setter client.dll:0xa3c700, meaning unknown
    bool m_bDefaultOnFlag17A;                           // +0x17a guess: the constructor stores true, meaning unknown
};
static_assert(offsetof(CChoreoScene, m_Events) == 0x08, "CChoreoScene::m_Events offset");
static_assert(offsetof(CChoreoScene, m_flCurrentTime) == 0x98, "CChoreoScene::m_flCurrentTime offset");
static_assert(offsetof(CChoreoScene, m_pfnPrint) == 0xc0, "CChoreoScene::m_pfnPrint offset");
static_assert(offsetof(CChoreoScene, m_SceneRamp) == 0xe8, "CChoreoScene::m_SceneRamp offset");
static_assert(offsetof(CChoreoScene, m_flPrecomputedStopTime) == 0x138, "CChoreoScene::m_flPrecomputedStopTime offset");
static_assert(offsetof(CChoreoScene, m_TimeZoomLookup) == 0x140, "CChoreoScene::m_TimeZoomLookup offset");
static_assert(offsetof(CChoreoScene, m_bitvecHasEventOfType) == 0x170, "CChoreoScene::m_bitvecHasEventOfType offset");
static_assert(offsetof(CChoreoScene, m_bSubScene) == 0x176, "CChoreoScene::m_bSubScene offset");
static_assert(sizeof(CChoreoScene) == 0x180, "CChoreoScene size");
