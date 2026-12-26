// client.dll: the console variables that are registered by string token. One static per file-scope initialiser of the module; the names, help texts and default
// values are the ones each initialiser loads.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

uint32_t MurmurHash2LowerCase(const char* pszStr, uint32_t nSeed); // src: client.dll:0xbf8b40; public tier1/generichash.h
extern bool g_bUpdateStringTokenDatabase;                          // src: client.dll:0x112d9a8; public tier1/utlstringtoken.h
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHashCode, const char* pStart, const char* pEnd, bool bExtraAddToDatabase); // src: tier0 export

// Called with the variable and its new value; the second form also gets the split screen slot (client.dll:0x1cf640, 0x64e1c0).
template <class T> using ConVarTokenChanged_t = void (*)(void* pConVar, const T* pNewValue);
template <class T> using ConVarTokenSlotChanged_t = void (*)(void* pConVar, int nSlot, const T* pNewValue);

// guess: every name of the two classes and the function below. src: client.dll:0x4e660 (the stack object and the call)
#pragma pack(push, 4) // stats_id (client.dll:0x9b70, not matched yet) has an 8-byte default value, also at +0x2c
template <class T> struct ConVarTokenSetup_t {
    ConVarTokenChanged_t<T> m_pfnChanged;         // +0x00 client.dll:0x13f7b, 0x18ed4
    ConVarTokenSlotChanged_t<T> m_pfnSlotChanged; // +0x08 client.dll:0x34c0a
    const char* m_pszHelpString;                  // +0x10
    int m_Unknown18[4];
    bool m_bHasDefault;                           // +0x28
    alignas(4) T m_DefaultValue;                  // +0x2c for every type, so it is a union in the original
    int m_Unknown30[3];
    int m_nUnknown3c;                             // +0x3c, -1 for most input variables

    ConVarTokenSetup_t() { memset(this, 0, sizeof(*this)); m_bHasDefault = true; }
};
#pragma pack(pop)
static_assert(offsetof(ConVarTokenSetup_t<bool>, m_pszHelpString) == 0x10, "m_pszHelpString");
static_assert(offsetof(ConVarTokenSetup_t<bool>, m_DefaultValue) == 0x2c, "m_DefaultValue");
static_assert(offsetof(ConVarTokenSetup_t<float>, m_nUnknown3c) == 0x3c, "m_nUnknown3c");

void RegisterTokenConVar(const char* pszName, int nScope, int nType, void* pSetup, void* pStorage); // src: client.dll:0xc06030

// The storage comes first and its token 8 bytes later; the objects lie 16 bytes apart (0x1173308, 0x1173318, 0x1173328).
template <class T, int SCOPE, int TYPE, bool UNKNOWN3C> class CTokenConVar {
public:
    CTokenConVar(const char* pszName, const char* pszHelpString, T defaultValue) {
        ConVarTokenSetup_t<T> setup;
        setup.m_DefaultValue = defaultValue;
        if (UNKNOWN3C)
            setup.m_nUnknown3c = -1;
        setup.m_pszHelpString = pszHelpString;
        m_nNameToken = MurmurHash2LowerCase(pszName, 0x31415926);
        if (g_bUpdateStringTokenDatabase)
            RegisterStringToken(m_nNameToken, pszName, nullptr, true);
        RegisterTokenConVar(pszName, SCOPE, TYPE, &setup, &m_pStorage);
    }
    // The form with a change callback sets the members in another order (client.dll:0x13f40, 0x18eb0, 0x34bd0).
    template <class CHANGED>
    CTokenConVar(const char* pszName, const char* pszHelpString, T defaultValue, CHANGED pfnChanged) {
        ConVarTokenSetup_t<T> setup;
        if (UNKNOWN3C)
            setup.m_nUnknown3c = -1;
        SetChanged(setup, pfnChanged);
        setup.m_pszHelpString = pszHelpString;
        setup.m_bHasDefault = true;
        setup.m_DefaultValue = defaultValue;
        m_nNameToken = MurmurHash2LowerCase(pszName, 0x31415926);
        if (g_bUpdateStringTokenDatabase)
            RegisterStringToken(m_nNameToken, pszName, nullptr, true);
        RegisterTokenConVar(pszName, SCOPE, TYPE, &setup, &m_pStorage);
    }
    ~CTokenConVar();

private:
    static void SetChanged(ConVarTokenSetup_t<T>& setup, ConVarTokenChanged_t<T> pfnChanged) { setup.m_pfnChanged = pfnChanged; }
    static void SetChanged(ConVarTokenSetup_t<T>& setup, ConVarTokenSlotChanged_t<T> pfnChanged) { setup.m_pfnSlotChanged = pfnChanged; }

    void* m_pStorage;      // +0x00
    uint32_t m_nNameToken; // +0x08
};

static CTokenConVar<bool, 2, 0, false> panorama_focus_world_panels("panorama_focus_world_panels", "when set request key focus when a world panel is enabled", false); // client.dll:0x19b0
static CTokenConVar<int, 2, 2, false> stats_bot_games_started_tutorial("stats_bot_games_started_tutorial", nullptr, 0); // client.dll:0x9c20
static CTokenConVar<int, 2, 2, false> stats_bot_games_finished_tutorial("stats_bot_games_finished_tutorial", nullptr, 0); // client.dll:0x9cc0
static CTokenConVar<int, 2, 2, false> stats_bot_games_started_easy("stats_bot_games_started_easy", nullptr, 0); // client.dll:0x9d60
static CTokenConVar<int, 2, 2, false> stats_bot_games_finished_easy("stats_bot_games_finished_easy", nullptr, 0); // client.dll:0x9e00
static CTokenConVar<int, 2, 2, false> stats_bot_games_started_total("stats_bot_games_started_total", nullptr, 0); // client.dll:0x9ea0
static CTokenConVar<int, 2, 2, false> stats_bot_games_finished_total("stats_bot_games_finished_total", nullptr, 0); // client.dll:0x9f40
static CTokenConVar<int, 2, 2, false> stats_games_total_minutes("stats_games_total_minutes", nullptr, 0); // client.dll:0x9fe0
static CTokenConVar<int, 2, 2, false> stats_games_total_rounds("stats_games_total_rounds", nullptr, 0); // client.dll:0xa080
static CTokenConVar<bool, 3, 0, true> pitchyaw_customaccel("pitchyaw_customaccel", nullptr, false); // client.dll:0x4e660
static CTokenConVar<float, 3, 5, true> pitchyaw_customaccel_scale("pitchyaw_customaccel_scale", nullptr, 0.0399999991f); // client.dll:0x4e700
static CTokenConVar<float, 3, 5, true> pitchyaw_customaccel_exponent("pitchyaw_customaccel_exponent", nullptr, 1.0f); // client.dll:0x4e850
static CTokenConVar<float, 0, 5, true> joy_vehicle_turn_lowend("joy_vehicle_turn_lowend", nullptr, 0.7f); // client.dll:0x4e900
static CTokenConVar<float, 0, 5, true> joy_vehicle_turn_lowmap("joy_vehicle_turn_lowmap", nullptr, 0.4f); // client.dll:0x4e9b0
static CTokenConVar<float, 0, 5, true> joy_sensitive_step0("joy_sensitive_step0", nullptr, 0.1f); // client.dll:0x4ea60
static CTokenConVar<float, 0, 5, true> joy_sensitive_step1("joy_sensitive_step1", nullptr, 0.4f); // client.dll:0x4eb10
static CTokenConVar<float, 0, 5, true> joy_sensitive_step2("joy_sensitive_step2", nullptr, 0.9f); // client.dll:0x4ebc0
static CTokenConVar<float, 0, 5, true> joy_lowend("joy_lowend", nullptr, 1.0f); // client.dll:0x4ec70
static CTokenConVar<float, 0, 5, true> joy_lowmap("joy_lowmap", nullptr, 1.0f); // client.dll:0x4ed20
static CTokenConVar<float, 0, 5, true> joy_accelscale("joy_accelscale", nullptr, 0.6f); // client.dll:0x4edd0
static CTokenConVar<float, 0, 5, true> joy_accelmax("joy_accelmax", nullptr, 1.0f); // client.dll:0x4ee80
static CTokenConVar<float, 0, 5, true> joy_pegged("joy_pegged", nullptr, 0.75f); // client.dll:0x4ef30
static CTokenConVar<bool, 0, 0, true> joy_virtual_peg("joy_virtual_peg", nullptr, false); // client.dll:0x4efe0
static CTokenConVar<float, 0, 5, true> joy_accel_filter("joy_accel_filter", nullptr, 0.2f); // client.dll:0x4f080
static CTokenConVar<float, 3, 5, true> joy_pitch_sensitivity("joy_pitch_sensitivity", nullptr, 3.0f); // client.dll:0x4f3b0
static CTokenConVar<float, 3, 5, true> joy_yaw_sensitivity("joy_yaw_sensitivity", nullptr, 3.0f); // client.dll:0x4f460
static CTokenConVar<float, 3, 5, true> joy_forward_sensitivity("joy_forward_sensitivity", nullptr, 1.0f); // client.dll:0x4f510
static CTokenConVar<float, 3, 5, true> joy_side_sensitivity("joy_side_sensitivity", nullptr, 1.0f); // client.dll:0x4f5c0
static CTokenConVar<bool, 3, 0, false> dota_camera_deatheffect("dota_camera_deatheffect", nullptr, true); // client.dll:0x58aa0
static CTokenConVar<float, 0, 5, true> input_downimpulsevalue("input_downimpulsevalue", nullptr, 0.7f); // client.dll:0x5a660
static CTokenConVar<float, 0, 5, true> input_upimpulsevalue("input_upimpulsevalue", nullptr, 0.3f); // client.dll:0x5a710

// guess: the names of the four callbacks. The first two send a panel event (client.dll:0x178c00, 0x178c90)
void OnUILayoutModeChanged(void* pConVar, const int* pNewValue);          // src: client.dll:0x178c00
void OnUIInputModeChanged(void* pConVar, const int* pNewValue);           // src: client.dll:0x178c90
void OnDrawUnitOutlinesChanged(void* pConVar, const bool* pNewValue);     // src: client.dll:0x1cf640
void OnVoiceRecordToggleChanged(void* pConVar, int nSlot, const int* pNewValue); // src: client.dll:0x64e1c0

static CTokenConVar<int, 2, 1, true> dac_ui_layout_mode("dac_ui_layout_mode", "Set UI Layout Mode ( 0 = mobile, 1 = PC )", 1, OnUILayoutModeChanged); // client.dll:0x13f40
static CTokenConVar<int, 2, 1, true> dac_ui_input_mode("dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )", 1, OnUIInputModeChanged); // client.dll:0x14000
static CTokenConVar<bool, 2, 0, true> dac_draw_unit_outlines("dac_draw_unit_outlines", "Toggle drawing unit outlines.", false, OnDrawUnitOutlinesChanged); // client.dll:0x18eb0
static CTokenConVar<int, 3, 1, true> voice_vox("voice_vox", "Voice chat uses a vox-style always on", 0, OnVoiceRecordToggleChanged); // client.dll:0x34bd0
