// FUN_001600 (host.dll): file-scope dynamic initializer that registers a tier0 logging channel.
// src: str "DAC Game Manager"
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char *name, void (*registerTags)(LoggingChannelID_t), int flags, int severity, Color color);

LoggingChannelID_t LOG_DAC_Game_Manager = LoggingSystem_RegisterLoggingChannel("DAC Game Manager", 0, 0, 2, Color(0xc3, 0xa5, 0x6e, 0xff));
