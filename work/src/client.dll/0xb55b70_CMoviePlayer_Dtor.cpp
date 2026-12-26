// src: RTTI (.?AVCMoviePlayer@panorama@@ in client.dll), str "~CMoviePlayer"
// Reconstructed panorama::CMoviePlayer::~CMoviePlayer (client.dll:0xb55b70, 567 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

class __declspec(dllimport) CVProfile {
public:
    void EnterScope(const char* pszName, int budgetGroupID, const char* pszBudgetGroupName, bool bDetail, int budgetFlags);
    void ExitScope();

    uint8_t m_bReserved[0x1020];
    int32_t m_nEnabled;
};

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

namespace panorama {

struct MoviePanelHandle {
    uint32_t m_nIndex;
    uint32_t m_nSerial;
};

struct MovieEventType_t {
    uint16_t m_unType;
};

struct MovieEventDelegate_t {
    void* m_pObj;
    void* m_pFunc;
};

extern MoviePanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50
extern MovieEventType_t g_Event_MovieA;       // src: client.dll:0x104c304
extern MovieEventType_t g_Event_MovieB;       // src: client.dll:0x104c300

#define MP_PAD4(n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3();
#define MP_PAD16(n) MP_PAD4(n##a) MP_PAD4(n##b) MP_PAD4(n##c) MP_PAD4(n##d)
#define MP_PAD64(n) MP_PAD16(n##a) MP_PAD16(n##b) MP_PAD16(n##c) MP_PAD16(n##d)

class IUIPanelMovie {
public:
    MP_PAD16(m0) MP_PAD16(m1) MP_PAD16(m2) // 0..47
    MP_PAD4(m3) MP_PAD4(m4)                // 48..55
    virtual void p56();
    virtual void DeleteAsync(int nFlags); // slot 57 (+0x1c8)
    virtual void p58(); virtual void p59();
    MP_PAD4(m5)                            // 60..63
    MP_PAD64(m6)                           // 64..127
    MP_PAD16(m7) MP_PAD16(m8) MP_PAD16(m9) // 128..175
    virtual void p176(); virtual void p177();
    virtual void p178(); virtual void p179(); virtual void p180(); virtual void p181();
    virtual void OnMovieTargetCleanup(); // slot 182 (+0x5b0)
};

#undef MP_PAD64
#undef MP_PAD16
#undef MP_PAD4

class CMovieTargetInner {
public:
    void* m_pReserved;
    IUIPanelMovie* m_pPanel; // +0x08
};

class CMovieTarget {
public:
    void SetAlpha(float flAlpha); // src: guess - client.dll:0xaf6830
    void* m_pSlots[5];            // +0x00..+0x27
    CMovieTargetInner* m_pInner;  // +0x28
};

class IUIPanelRefMovie {
public:
    virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3();
    virtual void r4(); virtual void r5(); virtual void r6();
    virtual void* GetPanel(); // slot 7 (+0x38)
};

class IUIEngineMovie {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual IUIPanelRefMovie* GetPanelRef(const MoviePanelHandle* pHandle); // slot 35 (+0x118)
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual void UnregisterEventHandler(const MovieEventType_t& type, const MovieEventDelegate_t& del); // slot 46 (+0x170)
};

extern IUIEngineMovie* g_pUIEngine; // src: client.dll:0x1121670

template <typename T>
struct CMoviePanelPtr {
    MoviePanelHandle m_hPanel;

    bool IsValid() const {
        return m_hPanel.m_nIndex != g_InvalidPanelHandle.m_nIndex ||
               m_hPanel.m_nSerial != g_InvalidPanelHandle.m_nSerial;
    }

    T* Get() {
        if (!IsValid())
            return nullptr;
        IUIEngineMovie* pEngine = g_pUIEngine;
        if (!pEngine)
            return nullptr;
        IUIPanelRefMovie* pRef = pEngine->GetPanelRef(&m_hPanel);
        if (pRef)
            return reinterpret_cast<T*>(pRef->GetPanel());
        m_hPanel = g_InvalidPanelHandle;
        return nullptr;
    }
};

struct CMovieSub20 {
    void Cleanup(); // src: guess - client.dll:0xb56ca0
};

struct CMovieMemberD0 {
    ~CMovieMemberD0(); // src: guess - client.dll:0xb63aa0
};

class CPanel2D {
public:
    virtual ~CPanel2D(); // src: client.dll:0xaf5df0
    void* m_pPanel;      // +0x08
    void* m_pField10;    // +0x10
    void* m_pField18;    // +0x18
};

class CVProfScopeMovie {
public:
    int32_t m_nEnabled;
    CVProfScopeMovie(const char* pszName, const char* pszGroup) {
        m_nEnabled = g_VProfCurrentProfile.m_nEnabled;
        if (m_nEnabled) {
            g_VProfCurrentProfile.EnterScope(pszName, 0, pszGroup, false, 4);
        }
    }
    ~CVProfScopeMovie() {
        if (m_nEnabled) {
            g_VProfCurrentProfile.ExitScope();
        }
    }
};

class CMoviePlayer : public CPanel2D {
public:
    ~CMoviePlayer() override;
    void StopInternal();        // src: guess - client.dll:0xb5bdb0
    bool OnEventA(void* pEv);   // src: guess - client.dll:0xb59b90
    bool OnEventB(void* pEv);   // src: guess - client.dll:0xb59bd0

    CMovieSub20* m_pSub20;                     // +0x20
    CMoviePanelPtr<IUIPanelMovie> m_hPanel28;  // +0x28
    void* m_pField30;                          // +0x30
    void* m_pField38;                          // +0x38
    void* m_pField40;                          // +0x40
    void* m_pField48;                          // +0x48
    void* m_pField50;                          // +0x50
    void* m_pField58;                          // +0x58
    CPanel2D* m_pFocusTarget;                  // +0x60 (src: client.dll:0xb5b0b0)
    void* m_pField68;                          // +0x68
    void* m_pField70;                          // +0x70
    void* m_pField78;                          // +0x78
    void* m_pField80;                          // +0x80
    void* m_pField88;                          // +0x88
    void* m_pField90;                          // +0x90
    void* m_pField98;                          // +0x98
    CMoviePanelPtr<CMovieTarget> m_hTargetA0;  // +0xa0
    void* m_pFieldA8;                          // +0xa8
    void* m_pFieldB0;                          // +0xb0
    void* m_pFieldB8;                          // +0xb8
    void* m_pFieldC0;                          // +0xc0
    void* m_pFieldC8;                          // +0xc8
    CMovieMemberD0 m_MemberD0;                 // +0xd0

    uint8_t m_aUnnamedTail[0xf0 - 0xd8]; // +0xd8; src: size passed to operator delete at client.dll:0xb55fc0
};

// client.dll:0xb55b70 (567 B)
CMoviePlayer::~CMoviePlayer() {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("~CMoviePlayer", 0, "PanoramaUI", false, 4);
    }

    if (m_hTargetA0.Get()) {
        CMovieTarget* pTarget = m_hTargetA0.Get();
        pTarget->m_pInner->m_pPanel->OnMovieTargetCleanup();
        pTarget->SetAlpha(0.1f);
    }

    if (IUIPanelMovie* pPanel = m_hPanel28.Get()) {
        pPanel->DeleteAsync(1);
    }

    StopInternal();
    m_pSub20->Cleanup();

    if (g_pUIEngine) {
        MovieEventDelegate_t delA;
        delA.m_pObj = this;
        bool (CMoviePlayer::*pfnA)(void*) = &CMoviePlayer::OnEventA;
        delA.m_pFunc = *reinterpret_cast<void**>(&pfnA);
        MovieEventType_t typeA = g_Event_MovieA;
        g_pUIEngine->UnregisterEventHandler(typeA, delA);
    }
    if (g_pUIEngine) {
        MovieEventDelegate_t delB;
        delB.m_pObj = this;
        bool (CMoviePlayer::*pfnB)(void*) = &CMoviePlayer::OnEventB;
        delB.m_pFunc = *reinterpret_cast<void**>(&pfnB);
        MovieEventType_t typeB = g_Event_MovieB;
        g_pUIEngine->UnregisterEventHandler(typeB, delB);
    }

    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

} // namespace panorama
