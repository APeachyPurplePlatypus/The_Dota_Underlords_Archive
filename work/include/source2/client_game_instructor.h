#pragma once
// The game instructor. src: RTTI .?AVC_GameInstructor@@; public SDK (Alien Swarm) c_gameinstructor.h / .cpp
#include <stdint.h>
#include <string.h>

#include "client_base_lesson.h"
#include "client_entities.h"
#include "tier1/convar.h"
#include "tier1/keyvalues.h"

// public SDK; a variable that disables a group of lessons
struct LessonGroupConVarToggle_t {
    ConVarRef var;              // +0x00
    char szLessonGroupName[64]; // +0x10

    explicit LessonGroupConVarToggle_t(const char* pchConVarName) : var(pchConVarName) {}
};
static_assert(sizeof(LessonGroupConVarToggle_t) == 0x50, "LessonGroupConVarToggle_t size");

struct EventClientUpdate_t; // gamesystem_event_types.h

class C_GameInstructor : public CGameEventListener {
public:
    C_GameInstructor();
    // The destructor is the implicit one: client.dll:0x7f87d0 does not store the vtable of this class.
    void FireGameEvent(IGameEvent* event) override; // client.dll:0x7f93c0

    bool Init();     // client.dll:0x7f8a50
    void Shutdown(); // client.dll:0x7f8c90

    void Update(const EventClientUpdate_t& msg); // client.dll:0x7f8df0

    bool ReadSaveData();  // client.dll:0x7f9d50
    bool WriteSaveData(); // client.dll:0x7fa130
    C_BasePlayer* GetLocalPlayer();                                               // client.dll:0x7fa470
    void EvaluateLessonsForGameRules();                                           // client.dll:0x7fa5d0
    bool UpdateActiveLesson(CBaseLesson* pLesson, const CBaseLesson* pRootLesson); // client.dll:0x7fa6e0
    void UpdateInactiveLesson(CBaseLesson* pLesson);                              // client.dll:0x7fa8a0
    void CloseOpportunity(CBaseLesson* pLesson);                                  // client.dll:0x7fa9b0
    void ReadLessonsFromFile(const char* pchFileName);                            // client.dll:0x7facd0

    CBaseLesson* GetLesson_Internal(const char* pchLessonName);
    void ResetDisplaysAndSuccesses();
    void MarkDisplayed(const char* pchLessonName);
    void CloseAllOpenOpportunities();
    void StopAllLessons();
    void InitLessonPrerequisites();

    CUtlVector<CBaseLesson*> m_Lessons;                              // +0x10
    CUtlVector<CBaseLesson*> m_OpenOpportunities;                    // +0x28
    CUtlVector<LessonGroupConVarToggle_t> m_LessonGroupConVarToggles; // +0x40
    KeyValues* m_pScriptKeys;                                        // +0x58
    bool m_bNoDraw;                                                  // +0x60
    bool m_bHiddenDueToOtherElements;                                // +0x61
    int m_iCurrentPriority;                                          // +0x64
    CHandle<C_BaseEntity> m_hLastSpectatedPlayer;                    // +0x68
    bool m_bSpectatedPlayerChanged;                                  // +0x6c
    char m_szPreviousStartSound[128];                                // +0x6d
    float m_fNextStartSoundTime;                                     // +0xf0
    int m_nSplitScreenSlot;                                          // +0xf4
    bool m_bHasLoadedSaveData;                                       // +0xf8
    bool m_bDirtySaveData;                                           // +0xf9
    bool m_bSavesLessons;                                            // +0xfa guess: name; "GameInstructor/SaveToSavegames"
};
static_assert(offsetof(C_GameInstructor, m_pScriptKeys) == 0x58, "m_pScriptKeys");
static_assert(offsetof(C_GameInstructor, m_fNextStartSoundTime) == 0xf0, "m_fNextStartSoundTime");
static_assert(sizeof(C_GameInstructor) == 0x100, "C_GameInstructor size");

constexpr int MAX_SPLITSCREEN_PLAYERS = 1; // public SDK const.h
extern C_GameInstructor g_GameInstructors[MAX_SPLITSCREEN_PLAYERS]; // src: client.dll:0x10b95c0; client.dll:0x7f8a50 looks for its slot in it

// public SDK; the active split screen slot is always 0 in this build
inline C_GameInstructor& GetGameInstructor() { return g_GameInstructors[0]; }

__declspec(dllimport) void ConColorMsg(const Color& clr, const char* pMsgFormat, ...); // src: imp:tier0.dll

// public SDK CBaseLesson::m_rgbaVerbosePlain ...; guess: which of the names belongs to which color
extern const Color g_rgbaVerbosePlain; // src: client.dll:0x10b9378
extern const Color g_rgbaVerboseName;  // src: client.dll:0x10b937c
extern const Color g_rgbaVerboseOpen;  // src: client.dll:0x10b9380
extern const Color g_rgbaVerboseClose; // src: client.dll:0x10b9384
extern const Color g_rgbaVerboseReady; // src: client.dll:0x10b9388
extern ConVar gameinstructor_verbose;  // src: client.dll:0x1167700

inline CBaseLesson* C_GameInstructor::GetLesson_Internal(const char* pchLessonName) {
    for (int i = 0; i < m_Lessons.Count(); ++i) {
        CBaseLesson* pLesson = m_Lessons[i];
        if (strcmp(pLesson->GetName(), pchLessonName) == 0)
            return pLesson;
    }
    return nullptr;
}

inline void C_GameInstructor::ResetDisplaysAndSuccesses() {
    if (gameinstructor_verbose.GetInt() > 0) {
        ConColorMsg(g_rgbaVerbosePlain, "GAME INSTRUCTOR: ");
        ConColorMsg(g_rgbaVerboseName, "Reset all lesson display and success counts.\n");
    }
    for (int i = 0; i < m_Lessons.Count(); ++i)
        m_Lessons[i]->ResetDisplaysAndSuccesses();
    m_bDirtySaveData = false;
}
