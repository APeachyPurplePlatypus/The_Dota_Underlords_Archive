// src: console command telemetry_toggle_timespan (registration server.dll:0x686d0); str "Custom time span %d"; imp
//      tier0.dll!g_VProfCurrentProfile, CVProfile::AssignNextTimespanId. guess: names of the two states.
class CCommandContext;
class CCommand;

class CVProfile {
public:
    __declspec(dllimport) int AssignNextTimespanId();
};
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...); // src: server.dll:0x2d8ef0

// The id of one named time span. guess: class name
class CTimespanId {
public:
    CTimespanId() : m_nId(0) { m_nId = g_VProfCurrentProfile.AssignNextTimespanId(); }
    ~CTimespanId() {}

    int m_nId;
};

static int s_nCustomTimespan;      // src: server.dll:0x12b53b0
static bool s_bCustomTimespanOpen; // src: server.dll:0x12b53b4

// server.dll:0x7fc160
void telemetry_toggle_timespan(const CCommandContext& context, const CCommand& args) {
    char szName[260];
    FormatToBuffer<260>(szName, "Custom time span %d", s_nCustomTimespan);

    static CTimespanId s_TimespanId;

    if (s_bCustomTimespanOpen)
        ++s_nCustomTimespan;
    s_bCustomTimespanOpen = !s_bCustomTimespanOpen;
}
