// src: RTTI (.?AVCChoreoEvent@@ : .?AVCChoreoObjectBase@@, .?AVICurveDataAccessor@@)
//      server.dll:0xb027c0 / client.dll:0xa37680 (CChoreoEvent::~CChoreoEvent, 1,495 B x 2)
//      server.dll:0xb02da0 / client.dll:0xa37c60 (CChoreoEvent::`scalar deleting destructor', 52 B x 2)
//      Member names follow public Source SDK choreoevent.h and choreo_event_ops_g15.h.
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class CChoreoActor;
class CChoreoChannel;
class CChoreoEvent;
class CChoreoScene;

// src: RTTI .?AVICurveDataAccessor@@; matches work/include/source2/choreo_scene.h
class ICurveDataAccessor {
public:
    virtual const char* GetCurveSourceName() const = 0;
    virtual int GetLoggingChannel() const = 0;
    virtual float GetDuration() = 0;
    virtual bool CurveHasEndTime() = 0;
    virtual int GetDefaultCurveType() = 0;
    virtual float GetDefaultCurveValue();
};

struct CExpressionSample;

struct CurveEdgeInfo_t {
    float m_flTime;
    float m_flZeroPos;
    int m_CurveType;
    bool m_bActive;
};
static_assert(sizeof(CurveEdgeInfo_t) == 0x10, "CurveEdgeInfo_t size");

class CCurveData {
public:
    ~CCurveData() { Clear(); }
    void Clear();

    ICurveDataAccessor* m_pAccessor;
    CUtlVector<CExpressionSample*> m_Ramp;
    CurveEdgeInfo_t m_RampEdgeInfo[2];
    CUtlVector<CExpressionSample*>* m_pRampCache;
};
static_assert(sizeof(CCurveData) == 0x48, "CCurveData size");

// src: RTTI .?AVCChoreoScene@@; only destructor is invoked via delete
class CChoreoScene : public ICurveDataAccessor {
public:
    const char* GetCurveSourceName() const override;
    int GetLoggingChannel() const override;
    float GetDuration() override;
    bool CurveHasEndTime() override;
    int GetDefaultCurveType() override;
    virtual ~CChoreoScene();
};

// src: RTTI .?AVCChoreoObjectBase@@ (first base of CChoreoEvent, CChoreoActor, CChoreoChannel)
class CChoreoObjectBase {
public:
    virtual bool ObjectSlot0();
    virtual bool ObjectSlot1();
    virtual bool ObjectSlot2();

    uint64_t m_nObjectData; // +0x08 guess: base object metadata, aligns ICurveDataAccessor to +0x10
};
static_assert(sizeof(CChoreoObjectBase) == 0x10, "CChoreoObjectBase size");

// src: RTTI .?AVCChoreoChannel@@
class CChoreoChannel : public CChoreoObjectBase {
public:
    CChoreoEvent* FindEventByID(int nID) const; // server.dll:0xb068d0
};

// src: public SDK choreoevent.h CEventRelativeTag (24 B)
class CEventRelativeTag {
public:
    CUtlString m_Name;
    float m_flPercentage;
    CChoreoEvent* m_pOwner;
};
static_assert(sizeof(CEventRelativeTag) == 0x18, "CEventRelativeTag size");

// src: public SDK choreoevent.h CFlexTimingTag (32 B)
class CFlexTimingTag : public CEventRelativeTag {
public:
    bool m_bLocked;
};
static_assert(sizeof(CFlexTimingTag) == 0x20, "CFlexTimingTag size");

// src: public SDK choreoevent.h CEventAbsoluteTag (24 B)
class CEventAbsoluteTag {
public:
    CUtlString m_Name;
    float m_flPercentage;
    bool m_bLocked : 1;
    bool m_bLinear : 1;
    bool m_bEntry : 1;
    bool m_bExit : 1;
    CChoreoEvent* m_pOwner;
};
static_assert(sizeof(CEventAbsoluteTag) == 0x18, "CEventAbsoluteTag size");

class CChoreoEvent : public CChoreoObjectBase, public ICurveDataAccessor {
public:
    enum { NUM_ABS_TAG_TYPES = 2 };

    virtual ~CChoreoEvent();
    void ClearAllRelativeTags(); // server.dll:0xb04ed0

    uint8_t m_nType;                                     // +0x18 public SDK EVENTTYPE
    uint8_t m_nMode;                                     // +0x19 guess
    uint16_t m_nFlags1A;                                 // +0x1a guess
    uint32_t m_nFlags1C;                                 // +0x1c guess
    CUtlString m_Name;                                   // +0x20 public SDK
    CUtlString m_Parameters;                             // +0x28 public SDK
    CUtlString m_Parameters2;                            // +0x30 public SDK
    CUtlString m_Parameters3;                            // +0x38 public SDK
    int32_t m_nID;                                       // +0x40 public SDK event ID
    int32_t m_nReserved44;                               // +0x44 guess
    float m_flStartTime;                                 // +0x48 public SDK
    float m_flEndTime;                                   // +0x4c public SDK
    float m_flDuration;                                  // +0x50 public SDK
    float m_flPitch;                                     // +0x54 public SDK
    float m_flYaw;                                       // +0x58 public SDK
    float m_flDistToTarget;                              // +0x5c public SDK
    CCurveData m_Ramp;                                   // +0x60..+0xa7 public SDK
    CUtlString m_szRelativeTagName;                      // +0xa8 public SDK
    CUtlString m_szRelativeWavName;                      // +0xb0 public SDK
    CChoreoActor* m_pActor;                              // +0xb8 public SDK
    CChoreoChannel* m_pChannel;                          // +0xc0 public SDK
    CUtlVector<CEventRelativeTag> m_RelativeTags;        // +0xc8..+0xdf public SDK
    CUtlVector<CFlexTimingTag> m_TimingTags;             // +0xe0..+0xf7 public SDK
    CUtlVector<CEventAbsoluteTag> m_AbsoluteTags[NUM_ABS_TAG_TYPES]; // +0xf8..+0x127 public SDK
    CUtlVector<CChoreoScene*> m_vecSubScenes;            // +0x128..+0x13f guess: owned subscene pointers
    CChoreoScene* m_pSubScene;                           // +0x140 public SDK
    float m_flGestureSequenceDuration;                   // +0x148 guess
    int32_t m_nReserved14C;                              // +0x14c guess
    void* m_pReserved150;                                // +0x150 guess
    CChoreoChannel* m_pOwnerChannel;                     // +0x158 guess: channel queried via FindEventByID
    void* m_pReserved160;                                // +0x160 guess
    void* m_pReserved168;                                // +0x168 guess
    void* m_pReserved170;                                // +0x170 guess
    void* m_pReserved178;                                // +0x178 guess
    CUtlString m_szCloseCaptionToken;                    // +0x180 public SDK
    const char* m_pszTagName;                            // +0x188 guess
    const char* m_pszTagWavName;                         // +0x190 guess
    CUtlVector<void*> m_vecFlexAnimationTracks;          // +0x198..+0x1af public SDK
    void* m_pReserved1B0;                                // +0x1b0 guess
    CUtlVector<CChoreoEvent*> m_vecDependencies;         // +0x1b8..+0x1cf public SDK
    int32_t m_nLoopCount;                                // +0x1d0 public SDK
    int32_t m_nNumLoopsRemaining;                        // +0x1d4 public SDK
    float m_flCloseCaptionDuration;                      // +0x1d8 public SDK
    int32_t m_nCloseCaptionType;                         // +0x1dc public SDK
    int8_t m_nStateFlags;                                // +0x1e0 guess
};
static_assert(offsetof(CChoreoEvent, m_Name) == 0x20, "CChoreoEvent::m_Name");
static_assert(offsetof(CChoreoEvent, m_Ramp) == 0x60, "CChoreoEvent::m_Ramp");
static_assert(offsetof(CChoreoEvent, m_szRelativeTagName) == 0xa8, "CChoreoEvent::m_szRelativeTagName");
static_assert(offsetof(CChoreoEvent, m_RelativeTags) == 0xc8, "CChoreoEvent::m_RelativeTags");
static_assert(offsetof(CChoreoEvent, m_TimingTags) == 0xe0, "CChoreoEvent::m_TimingTags");
static_assert(offsetof(CChoreoEvent, m_AbsoluteTags) == 0xf8, "CChoreoEvent::m_AbsoluteTags");
static_assert(offsetof(CChoreoEvent, m_vecSubScenes) == 0x128, "CChoreoEvent::m_vecSubScenes");
static_assert(offsetof(CChoreoEvent, m_pSubScene) == 0x140, "CChoreoEvent::m_pSubScene");
static_assert(offsetof(CChoreoEvent, m_pOwnerChannel) == 0x158, "CChoreoEvent::m_pOwnerChannel");
static_assert(offsetof(CChoreoEvent, m_szCloseCaptionToken) == 0x180, "CChoreoEvent::m_szCloseCaptionToken");
static_assert(offsetof(CChoreoEvent, m_vecFlexAnimationTracks) == 0x198, "CChoreoEvent::m_vecFlexAnimationTracks");
static_assert(offsetof(CChoreoEvent, m_vecDependencies) == 0x1b8, "CChoreoEvent::m_vecDependencies");
static_assert(sizeof(CChoreoEvent) == 0x1e8, "CChoreoEvent size");

CChoreoEvent::~CChoreoEvent() {
    while (m_vecSubScenes.Count() > 0) {
        CChoreoScene* pScene = m_vecSubScenes[0];
        if (pScene) {
            m_vecSubScenes.Remove(0);
            delete pScene;
        }
    }
    m_vecFlexAnimationTracks.RemoveAll();
    ClearAllRelativeTags();
    CChoreoEvent** pEnd = m_vecDependencies.Base() + m_vecDependencies.Count();
    for (CChoreoEvent** pp = m_vecDependencies.Base(); pp != pEnd; ++pp) {
        CChoreoEvent* pEv = *pp;
        if (pEv->m_nID != 0 && pEv->m_pOwnerChannel != nullptr) {
            CChoreoEvent* pParent = pEv->m_pOwnerChannel->FindEventByID(pEv->m_nID);
            if (pParent && pParent->m_vecDependencies.Count() != 0) {
                pParent->m_vecDependencies.FindAndRemove(pEv);
            }
        }
        pEv->m_nID = 0;
    }
    delete m_pSubScene;
}
