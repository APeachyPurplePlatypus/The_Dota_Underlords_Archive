#pragma once
// CStatusTagProxy: hands the status tags of an animation graph to the callbacks registered for their name.
// src: RTTI .?AVCStatusTagProxy@@ (server.dll:0xee1888, slots 0x6f13f0 and 0x6f1490); str "AnimGraph Status Tag: \"%s\" %s at %.2f\n",
//      "const unsigned int __cdecl IStatusAnimTag::MyTypeID(void)"
// guess: every member name.
#include "anim_tag_listener_helper.h"
#include "tier1/utlhashtable.h"
#include "tier1/utlvector.h"
#include "tier1_containers.h" // CUtlStringToken

class IStatusAnimTag {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }

    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CUtlStringToken GetStatusName(); // slot 3 (+0x18)
};

inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) { return a.m_nHashCode == b.m_nHashCode; }
template <>
struct DefaultHashFunctor<CUtlStringToken> {
    uint32_t operator()(const CUtlStringToken& token) const { return token.m_nHashCode; }
};

enum StatusTagEvent_t { STATUS_TAG_FIRED = 0, STATUS_TAG_START = 1, STATUS_TAG_END = 2 };

struct StatusTagDelegate_t {
    void* m_pTarget;                                               // +0x00
    void (*m_pfnCallback)(void* pTarget, StatusTagEvent_t nEvent); // +0x08

    void operator()(StatusTagEvent_t nEvent) const { m_pfnCallback(m_pTarget, nEvent); }
};

struct StatusTagCallback_t {
    enum { ON_START = 1 << 0, ON_END = 1 << 1 };

    StatusTagDelegate_t m_Callback; // +0x00
    uint8_t m_nEvents;              // +0x10
};
static_assert(sizeof(StatusTagCallback_t) == 0x18, "StatusTagCallback_t size");

typedef CUtlHashtable<CUtlStringToken, CUtlVector<StatusTagCallback_t>> StatusTagCallbackTable_t;

class CStatusTagProxy : public IAnimTagListener {
public:
    void OnAnimTag(IAnimTag* pTag, void* pArg) override; // server.dll:0x6f1490 (600 B), client.dll:0x5e48c0; pArg points to a StatusTagEvent_t

    StatusTagCallbackTable_t m_Callbacks; // +0x08
    AnimTagRefPtr m_Owner;                // +0x28
};
static_assert(sizeof(CStatusTagProxy) == 0x30, "CStatusTagProxy size");
