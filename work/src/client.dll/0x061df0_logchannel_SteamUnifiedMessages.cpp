// File-scope dynamic initializer that registers the tier0 logging channel used by the Steam
// unified-messages client code (name, register-tags callback, flags 0, severity 1, colour).
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char *name, void (*registerTags)(LoggingChannelID_t), int flags, int severity, Color color);
void FUN_00979690(LoggingChannelID_t);
// src: str "SteamUnifiedMessages"
LoggingChannelID_t LOG_061df0 = LoggingSystem_RegisterLoggingChannel("SteamUnifiedMessages", FUN_00979690, 0, 1, Color(0xff, 0x80, 0x80, 0xff));
