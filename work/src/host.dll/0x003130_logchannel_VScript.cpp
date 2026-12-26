// FUN_003130 (host.dll): file-scope dynamic initializer that registers a tier0 logging channel.
// src: str "VScript"
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char *name, void (*registerTags)(LoggingChannelID_t), int flags, int severity, Color color);

LoggingChannelID_t LOG_VScript = LoggingSystem_RegisterLoggingChannel("VScript", 0, 0, 2, Color(0xf5, 0xaf, 0xee, 0xff));
