#pragma once
// src: RTTI (.?AV?$CAnimTagListenerHelper@VISequenceFinishedAnimTag@@@@,
//            .?AV?$CAnimTagListenerHelper@VIPostGraphIKTag@@@@,
//            .?AV?$CAnimTagListenerHelper@VIPostGraphIKChainBlendTag@@@@,
//            .?AV?$CAnimTagListenerHelper@VIClothSettingsAnimTag@@@@,
//            .?AV?$CAnimTagListenerHelper@VIParticleAnimTag@@@@);
//      str __FUNCSIG__ MyTypeID strings in server.dll & client.dll;
//      disasm server.dll:0x721b10, 0x7acc30, 0x7acac0, 0x434af0, 0x434980 & client.dll twins (178 B x10 = 1,780 B).
// Canonical Source 2 CAnimTagListenerHelper<T> header.

#include "anim_tag_listener.h"
#include "tier1/utlstring.h"

extern unsigned int AnimTagHashFuncSig(const char* pszSig); // src: server.dll:0xbdf2c0

class IAnimTag {
public:
    virtual ~IAnimTag() = 0;
    virtual void* QueryTagInterface(unsigned int nTypeID) = 0; // slot 1 (+0x08)
};

class ISequenceFinishedAnimTag {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }
};

class IPostGraphIKTag {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }

    virtual void v00(); virtual void v01(); virtual void v02();
    virtual float GetMasterBlendValue(); // slot 3 (+0x18) guess: name; client.dll:0x7757b0
};

class IPostGraphIKChainBlendTag {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }

    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CUtlString GetChainName();   // slot 3 (+0x18) guess: name; client.dll:0x7758f0
    virtual float GetBlendInDuration();  // slot 4 (+0x20) guess: name
    virtual float GetBlendOutDuration(); // slot 5 (+0x28) guess: name
};

class IClothSettingsAnimTag : public IAnimTag {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }

    virtual const char* GetTagName() const = 0; // slot 2 (+0x10) guess: name
    virtual float GetTargetValue() = 0;         // slot 3 (+0x18) guess: name; client.dll:0x5e8c00, server.dll:0x6f5880
    virtual float GetFadeInTime() = 0;          // slot 4 (+0x20) guess: name
    virtual float GetFadeOutTime() = 0;         // slot 5 (+0x28) guess: name
    virtual uint32_t GetSettingToken() = 0;     // slot 6 (+0x30) guess: name
};

class IParticleAnimTag {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }
};

// guess: name. The part of a graph that knows its tags (slot 29 of the graph instance).
class IAnimTagManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual AnimTagRefPtr AddListener(unsigned int nTypeID, IAnimTagListener* pListener); // slot 3 (+0x18) guess: name; server.dll:0x6fefea, 0x78aa5d
};

extern void* GetAnimTagTarget(void* pObject); // guess: name; returns its argument. src: server.dll:0xa21b0

template <typename T>
struct CAnimTagDelegate {
    void* m_pTarget;                                             // +0x00
    void (*m_pfnCallback)(void* pTarget, T* pTag, void* pArg);   // +0x08

    AnimTagRefPtr m_Owner;                                      // +0x10

    void Clear() {
        m_Owner = nullptr;
        m_pTarget = nullptr;
        m_pfnCallback = nullptr;
    }

    bool IsValid() const { return m_pTarget || m_pfnCallback; }
    void Invoke(T* pTag, void* pArg) const { m_pfnCallback(m_pTarget, pTag, pArg); }
};

template <typename T>
class CAnimTagListenerHelper : public IAnimTagListener {
public:
    CAnimTagListenerHelper() {
        m_Delegate.m_pTarget = nullptr;
        m_Delegate.m_pfnCallback = nullptr;
        m_Delegate.m_Owner.m_pObj = nullptr;
    }
    ~CAnimTagListenerHelper() override { m_Delegate.Clear(); }

    void OnAnimTag(IAnimTag* pTag, void* pArg) override {
        if (!m_Delegate.IsValid()) {
            return;
        }
        if (!pTag) {
            return;
        }
        T* pTyped = static_cast<T*>(pTag->QueryTagInterface(T::MyTypeID()));
        if (pTyped) {
            m_Delegate.Invoke(pTyped, pArg);
        }
    }

    // guess: name. src: server.dll:0x78a950 (two uses), 0x6febc0
    template <class Graph, class Target, class Arg>
    void Register(Graph* pGraph, Target* pTarget, void (Target::*pfnCallback)(T*, Arg)) {
        void* pReceiver = GetAnimTagTarget(pTarget);
        AnimTagRefPtr owner = pGraph->GetTagManager()->AddListener(T::MyTypeID(), this);
        m_Delegate.m_Owner = static_cast<AnimTagRefPtr&&>(owner);
        m_Delegate.m_pTarget = pReceiver;
        m_Delegate.m_pfnCallback = reinterpret_cast<void (*&)(void*, T*, void*)>(pfnCallback);
    }

    CAnimTagDelegate<T> m_Delegate; // +0x08
};
static_assert(sizeof(CAnimTagListenerHelper<IParticleAnimTag>) == 0x20, "particle listener size");
