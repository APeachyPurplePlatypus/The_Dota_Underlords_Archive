// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// Batch 12: CUtlRBTree::NewNode instantiations (client.dll)
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };
    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <class T, class A = CUtlMemory<T, int> >
class CUtlVector {
public:
    int m_Size;
    A m_Memory;
    CUtlVector() : m_Size(0), m_Memory() {}
};

// --- 1. client.dll:0x127800 (601 B, 4ch) EventDiffCache_t::Claim_t ---
// --- 2. client.dll:0x127a60 (638 B, 5ch) EventDiffCache_t::Challenge_t ---
class EventClaimID_t {
public:
    uint16_t m_Value;
    EventClaimID_t() : m_Value(0) {}
    bool operator<(const EventClaimID_t& o) const { return m_Value < o.m_Value; }
};

class EventChallengeSlotID_t {
public:
    uint16_t m_Value;
    EventChallengeSlotID_t() : m_Value(0) {}
    bool operator<(const EventChallengeSlotID_t& o) const { return m_Value < o.m_Value; }
};

struct EventDiffCache_t {
    struct Claim_t {
        uint16_t m_wValue;
        Claim_t() : m_wValue(0) {}
    };
    struct Challenge_t {
        uint16_t m_w00;
        uint8_t m_b02;
        uint32_t m_u04;
        uint8_t m_b08;
        uint32_t m_u0c;
        uint32_t m_u10;
        uint8_t m_b14;
        Challenge_t()
            : m_w00(0), m_b02(0), m_u04(0), m_b08(0), m_u0c(0), m_u10(0), m_b14(0) {}
    };
};
static_assert(sizeof(EventDiffCache_t::Challenge_t) == 0x18, "EventDiffCache_t::Challenge_t size");

typedef CUtlMap<EventClaimID_t, EventDiffCache_t::Claim_t, int, CDefLess<EventClaimID_t> > EventDiffClaimMap_t;
template int CUtlRBTree<EventDiffClaimMap_t::Node_t, int, EventDiffClaimMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<EventDiffClaimMap_t::Node_t, int>, int> >::NewNode(const EventDiffClaimMap_t::Node_t*);

typedef CUtlMap<EventChallengeSlotID_t, EventDiffCache_t::Challenge_t, int, CDefLess<EventChallengeSlotID_t> > EventDiffChallengeMap_t;
template int CUtlRBTree<EventDiffChallengeMap_t::Node_t, int, EventDiffChallengeMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<EventDiffChallengeMap_t::Node_t, int>, int> >::NewNode(const EventDiffChallengeMap_t::Node_t*);

// --- 3. client.dll:0x128460 (607 B, 5ch) EventDataCacheKey_t -> CAsyncDataCache<...>::DataContainer_t* ---
struct EventDataCacheKey_t {
    uint32_t m_u00;
    uint16_t m_w04;
    EventDataCacheKey_t() : m_u00(0), m_w04(0) {}
    bool operator<(const EventDataCacheKey_t& o) const { return m_u00 < o.m_u00 || (m_u00 == o.m_u00 && m_w04 < o.m_w04); }
};
class CMsgGCToClientEventInfo;
template <typename K, typename V>
struct CAsyncDataCache {
    struct DataContainer_t {};
};
typedef CUtlMap<EventDataCacheKey_t, CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>::DataContainer_t*, int, CDefLess<EventDataCacheKey_t> > EventDataCacheMap_t;
template int CUtlRBTree<EventDataCacheMap_t::Node_t, int, EventDataCacheMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<EventDataCacheMap_t::Node_t, int>, int> >::NewNode(const EventDataCacheMap_t::Node_t*);

// --- 4. client.dll:0x225870 (603 B, 3ch) CDAC_UI_Settings_Panel::FindAspectMatches::result_t ---
struct RenderDisplayMode_t;
class CDAC_UI_Settings_Panel {
private:
    void FindAspectMatches(int, bool, const CUtlVector<RenderDisplayMode_t>&, unsigned int, int, int, int, unsigned int);
};
extern void EmitResultNewNode(void* pFn);
void CDAC_UI_Settings_Panel::FindAspectMatches(int, bool, const CUtlVector<RenderDisplayMode_t>&, unsigned int, int, int, int, unsigned int) {
    struct result_t {
        uint64_t m_Value;
    };
    typedef CUtlRBTree<result_t, unsigned short, bool (*)(const result_t&, const result_t&), CUtlMemory<UtlRBTreeNode_t<result_t, unsigned short>, unsigned short> > ResultTree_t;
    unsigned short (ResultTree_t::*pfn)(const result_t*) = &ResultTree_t::NewNode;
    EmitResultNewNode(*(void**)&pfn);
}

// --- 5. client.dll:0x729e50 (667 B, 3ch) ParticleIndex_t -> CUtlVector<CGameParticleQueuedMessage>* ---
class ParticleIndex_t {
public:
    int32_t m_Value;
    ParticleIndex_t() : m_Value(-1) {}
    bool operator<(const ParticleIndex_t& o) const { return m_Value < o.m_Value; }
};
class CGameParticleQueuedMessage;
typedef CUtlMap<ParticleIndex_t, CUtlVector<CGameParticleQueuedMessage>*, short, CDefLess<ParticleIndex_t> > ParticleQueuedMsgMap_t;
template short CUtlRBTree<ParticleQueuedMsgMap_t::Node_t, short, ParticleQueuedMsgMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<ParticleQueuedMsgMap_t::Node_t, short>, short> >::NewNode(const ParticleQueuedMsgMap_t::Node_t*);

// --- 6. client.dll:0x088da0 (694 B, 3ch) CBaseWorldPanel::basepanel_percontext_data_t ---
// --- 7. client.dll:0x089060 (679 B, 3ch) CPanoramaWorldPanel::panoramapanel_percontext_data_t ---
extern float g_flWorldPanelDefaultA; // src: client.dll:0x111d058
extern float g_flWorldPanelDefaultB; // src: client.dll:0x111d05c

struct CBaseWorldPanel {
    struct basepanel_percontext_data_t {
        bool m_b00;
        bool m_b01;
        bool m_b02;
        float m_f04;
        float m_f08;
        float m_f0c;
        float m_f10;
        basepanel_percontext_data_t()
            : m_b00(false), m_b01(false), m_b02(false),
              m_f04(0.0f), m_f08(g_flWorldPanelDefaultA), m_f0c(g_flWorldPanelDefaultB), m_f10(0.0f) {}
        basepanel_percontext_data_t(const basepanel_percontext_data_t& o)
            : m_b00(o.m_b00), m_b01(o.m_b01), m_b02(o.m_b02),
              m_f04(o.m_f04), m_f08(o.m_f08), m_f0c(o.m_f0c), m_f10(o.m_f10) {}
    };
};
static_assert(sizeof(CBaseWorldPanel::basepanel_percontext_data_t) == 0x14, "basepanel_percontext_data_t size");
typedef CUtlMap<unsigned int, CBaseWorldPanel::basepanel_percontext_data_t, unsigned short> BaseWorldPanelCtxMap_t;
template unsigned short CUtlRBTree<BaseWorldPanelCtxMap_t::Node_t, unsigned short, BaseWorldPanelCtxMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<BaseWorldPanelCtxMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(const BaseWorldPanelCtxMap_t::Node_t*);

struct CPanoramaWorldPanel {
    struct panoramapanel_percontext_data_t {
        void* m_p00;
        void* m_p08;
        void* m_p10;
        void* m_p18;
        float m_f20;
        float m_f24;
        panoramapanel_percontext_data_t()
            : m_p00(nullptr), m_p08(nullptr), m_p10(nullptr), m_p18(nullptr),
              m_f20(g_flWorldPanelDefaultA), m_f24(g_flWorldPanelDefaultB) {}
        panoramapanel_percontext_data_t(const panoramapanel_percontext_data_t& o)
            : m_p00(o.m_p00), m_p08(o.m_p08), m_p10(o.m_p10), m_p18(o.m_p18),
              m_f20(o.m_f20), m_f24(o.m_f24) {}
    };
};
static_assert(sizeof(CPanoramaWorldPanel::panoramapanel_percontext_data_t) == 0x28, "panoramapanel_percontext_data_t size");
typedef CUtlMap<unsigned int, CPanoramaWorldPanel::panoramapanel_percontext_data_t, unsigned short> PanoramaWorldPanelCtxMap_t;
template unsigned short CUtlRBTree<PanoramaWorldPanelCtxMap_t::Node_t, unsigned short, PanoramaWorldPanelCtxMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<PanoramaWorldPanelCtxMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(const PanoramaWorldPanelCtxMap_t::Node_t*);

// --- 8. client.dll:0x3246f0 (608 B, 3ch) CUtlMap<CFieldPath, unsigned char*, unsigned short> ---
class CFieldPath {
public:
    uint64_t m_u00;
    uint64_t m_u08;
    uint16_t m_w10;
    uint8_t m_b12;
    CFieldPath() : m_w10(0), m_b12(0) {}
};
typedef CUtlMap<CFieldPath, unsigned char*, unsigned short> FieldPathMap_t;
template <>
struct CUtlMap<CFieldPath, unsigned char*, unsigned short>::Node_t {
    CFieldPath key;
    unsigned char* elem;
    Node_t() {}
    Node_t(const Node_t& o); // src: client.dll:0x3245d0
};
template unsigned short CUtlRBTree<FieldPathMap_t::Node_t, unsigned short, FieldPathMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<FieldPathMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(const FieldPathMap_t::Node_t*);

// --- 9. client.dll:0x8162c0 & 0x816510 (587 B x2, 3ch) unsigned int index ---
struct RawUtlVector_t {
    int m_Size;
    void* m_pMemory;
    int m_nAlloc;
    int m_nGrowSize;
    RawUtlVector_t() : m_Size(0), m_pMemory(nullptr), m_nAlloc(0), m_nGrowSize(0) {}
};
struct Vec32MapNode_t {
    uint32_t m_Key;
    RawUtlVector_t m_Vec;
    Vec32MapNode_t() : m_Key(0) {}
    Vec32MapNode_t(const Vec32MapNode_t& o); // src: client.dll:0x8161f0
};
static_assert(sizeof(Vec32MapNode_t) == 0x20, "Vec32MapNode_t size");
template unsigned int CUtlRBTree<Vec32MapNode_t, unsigned int, bool (*)(const Vec32MapNode_t&, const Vec32MapNode_t&), CUtlMemory<UtlRBTreeNode_t<Vec32MapNode_t, unsigned int>, unsigned int> >::NewNode(const Vec32MapNode_t*);

// --- 10. client.dll:0x1b74c0 (722 B, 1ch) CUtlMap<unsigned int, SNotificationInfo, unsigned short> ---
extern void UtlVector_InsertMultipleU64(void* pVec, int elem, int num); // src: client.dll:0x088c60

struct NotificationVec_t {
    int m_Size;
    uint64_t* m_pMemory;
    int m_nAlloc;
    int m_nGrowSize;

    NotificationVec_t() : m_Size(0), m_pMemory(nullptr), m_nAlloc(0), m_nGrowSize(0) {}
    void SetCount(int count) {
        int nOld = m_Size;
        int nDelta = count - nOld;
        if (nDelta > 0) {
            UtlVector_InsertMultipleU64(this, nOld, nDelta);
        } else if (nDelta < 0) {
            m_Size = count;
        }
    }
    void CopyArray(const NotificationVec_t& o) {
        if (&o != this) {
            int nNew = o.m_Size;
            SetCount(nNew);
            for (int i = 0; i < nNew; ++i) {
                m_pMemory[i] = o.m_pMemory[i];
            }
        }
    }
    NotificationVec_t(const NotificationVec_t& o) : m_Size(0), m_pMemory(nullptr), m_nAlloc(0), m_nGrowSize(0) {
        CopyArray(o);
    }
};

struct SNotificationInfo {
    NotificationVec_t m_Vec;
    uint64_t m_u18;
    bool m_b20;

    SNotificationInfo() : m_b20(false) {}
    SNotificationInfo(const SNotificationInfo& o) : m_Vec(o.m_Vec), m_u18(o.m_u18), m_b20(o.m_b20) {}
};
static_assert(sizeof(SNotificationInfo) == 0x28, "SNotificationInfo size");
typedef CUtlMap<unsigned int, SNotificationInfo, unsigned short> NotificationInfoMap_t;
template unsigned short CUtlRBTree<NotificationInfoMap_t::Node_t, unsigned short, NotificationInfoMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<NotificationInfoMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(const NotificationInfoMap_t::Node_t*);
