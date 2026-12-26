// File-scope dynamic initializer that registers a tier0 logging channel. The channel id is never read, so the
// link-time build (/GL) drops the store. src: str "GlobalState"
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char* pName, void (*pfnRegisterTags)(LoggingChannelID_t), int nFlags, int nSeverity, Color color);

// client.dll:0x03afa0
static LoggingChannelID_t LOG_GLOBALSTATE = LoggingSystem_RegisterLoggingChannel("GlobalState", 0, 0, 2, Color(0xc5, 0xff, 0xa2, 0xff)); // guess: name
