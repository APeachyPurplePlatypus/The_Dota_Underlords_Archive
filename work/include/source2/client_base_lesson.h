#pragma once
// A lesson of the game instructor. src: public SDK (Alien Swarm) c_baselesson.h; this build has no RTTI for the class.
// The members of the derived lesson classes that the instructor uses stand here too, because nothing shows where one class ends.
#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"
#include "tier1/utlsymbol.h"
#include "tier1/utlvector.h"

extern CUtlSymbolTable g_InstructorSymbolTable; // src: client.dll:0x1165e90; public SDK CGameInstructorSymbol::sm_SymbolTable

class CGameInstructorSymbol : public CUtlSymbol { // public SDK name; members as in DECLARE_PRIVATE_SYMBOLTYPE of utlsymbol.h
public:
    CGameInstructorSymbol() {}
    CGameInstructorSymbol(const char* pStr) : CUtlSymbol(g_InstructorSymbolTable.AddString(pStr)) {}
    const char* String() const { return g_InstructorSymbolTable.String(m_Id); }
};

enum LessonInstanceType { // public SDK c_baselesson.h
    LESSON_INSTANCE_MULTIPLE,
    LESSON_INSTANCE_SINGLE_OPEN,
    LESSON_INSTANCE_FIXED_REPLACE,
    LESSON_INSTANCE_SINGLE_ACTIVE,
};

class CBaseLesson : public CGameEventListener {
public:
    ~CBaseLesson() override;
    virtual void InitPrerequisites();   // slot 2 (+0x10) client.dll:0x7f8b4b; public SDK names from here on
    virtual void Start();               // slot 3 (+0x18) client.dll:0x7fa7a7
    virtual void Stop();                // slot 4 (+0x20) client.dll:0x7fa977
    virtual void OnOpen();              // slot 5
    virtual void Update();              // slot 6 (+0x30) client.dll:0x7fa845
    virtual void UpdateInactive();      // slot 7 (+0x38) client.dll:0x7fa991
    virtual bool ShouldDisplay() const; // slot 8 (+0x40) client.dll:0x7fa7ba
    virtual bool IsVisible() const;     // slot 9
    virtual bool WasDisplayed() const;  // slot 10 (+0x50) client.dll:0x7fa9d2

    const char* GetName() const { return m_stringName.String(); }
    const char* GetCloseReason() const { return m_stringCloseReason.String(); }
    const char* GetGroup() const { return m_stringLessonGroup.String(); }
    bool HasStarted() const { return m_fStartTime > 0.0f; } // guess: name
    CBaseLesson* GetRoot() const { return m_pRoot; }
    bool IsInstanceActive() const { return m_bInstanceActive; }
    void SetInstanceActive(bool bInstanceActive) { m_bInstanceActive = bInstanceActive; }
    bool IsOpenOpportunity() const { return m_bIsOpenOpportunity; }
    bool IsLearned() const;
    bool IsLocked() const;
    bool IsTimedOut();
    bool NoPriority() const { return m_iPriority == 0; }
    bool CanOpenWhenDead() const { return m_bCanOpenWhenDead; }
    void SetCloseReason(const char* pchReason);
    void SetEnabled(bool bEnabled) { m_bDisabled = !bEnabled; }
    bool IncDisplayCount();
    void SetStartTime();
    void ResetStartTime();
    void ResetDisplaysAndSuccesses();

    CBaseLesson* m_pRoot;                       // +0x10
    CUtlVector<CBaseLesson*> m_Prerequisites;   // +0x18 guess: from the order in the public SDK
    uint8_t m_Opaque30[0x18];                   // +0x30 // RULE-EXCEPTION: filler-member, not read by a known function
    CGameInstructorSymbol m_stringCloseReason;  // +0x48
    CGameInstructorSymbol m_stringName;         // +0x4a
    bool m_bInstanceActive : 1;                 // +0x4c client.dll:0x7f8f22
    bool m_bWasDisplayed : 1;                   // cleared at client.dll:0x7fafb0
    bool m_bUnknownBit2 : 1;
    bool m_bIsOpenOpportunity : 1;              // client.dll:0x7fa7aa
    int32_t m_iInstanceType;                    // +0x50 LessonInstanceType, client.dll:0x7f8f1c
    int32_t m_iPriority;                        // +0x54
    uint8_t m_Opaque58[0x14];                   // +0x58 // RULE-EXCEPTION: filler-member, not read by a known function
    int32_t m_iDisplayLimit;                    // +0x6c
    int32_t m_iDisplayCount;                    // +0x70
    int32_t m_nUnknown74;                       // +0x74
    int32_t m_iSuccessLimit;                    // +0x78
    int32_t m_iSuccessCount;                    // +0x7c
    int32_t m_nUnknown80;                       // +0x80
    float m_fLockDuration;                      // +0x84 client.dll:0x7f9208
    float m_fTimeout;                           // +0x88 client.dll:0x7f8fc4
    float m_fInitTime;                          // +0x8c client.dll:0x7f914d
    float m_fStartTime;                         // +0x90
    float m_fLockTime;                          // +0x94 client.dll:0x7f9237
    int32_t m_nUnknown98;                       // +0x98
    bool m_bHasPlayedOnStartSound;              // +0x9c
    uint8_t m_Opaque9d[3];                      // +0x9d // RULE-EXCEPTION: filler-member, members of the derived lesson classes
    CGameInstructorSymbol m_stringLessonGroup;  // +0xa0 client.dll:0x7fa66d; guess: name
    bool m_bCanOpenWhenDead;                    // +0xa2 client.dll:0x7f978c
    bool m_bBumpWithTimeoutWhenLearned;         // +0xa3 client.dll:0x7f901c
    bool m_bCanTimeoutWhileInactive;            // +0xa4 client.dll:0x7f915a
    bool m_bDisabled;                           // +0xa5 public SDK SetEnabled; client.dll:0x7fa5ff
};
static_assert(offsetof(CBaseLesson, m_stringCloseReason) == 0x48, "m_stringCloseReason");
static_assert(offsetof(CBaseLesson, m_iPriority) == 0x54, "m_iPriority");
static_assert(offsetof(CBaseLesson, m_iDisplayLimit) == 0x6c, "m_iDisplayLimit");
static_assert(offsetof(CBaseLesson, m_fStartTime) == 0x90, "m_fStartTime");
static_assert(offsetof(CBaseLesson, m_bDisabled) == 0xa5, "m_bDisabled");

extern bool g_bInstructorDisabled; // src: client.dll:0x118e820; guess: name, limits of the lessons do not count while it is set

inline bool CBaseLesson::IsLearned() const {
    if (g_bInstructorDisabled)
        return false;
    if (m_iDisplayLimit > 0 && m_iDisplayCount >= m_iDisplayLimit)
        return true;
    if (m_iSuccessLimit > 0 && m_iSuccessCount >= m_iSuccessLimit)
        return true;
    return false;
}

inline void CBaseLesson::ResetDisplaysAndSuccesses() {
    m_bWasDisplayed = false;
    m_iDisplayCount = 0;
    m_iSuccessCount = 0;
}

inline bool CBaseLesson::IncDisplayCount() {
    if (m_iDisplayCount < m_iDisplayLimit) {
        m_iDisplayCount++;
        return true;
    }
    return false;
}
