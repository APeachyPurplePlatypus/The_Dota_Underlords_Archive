// FUN_0151e0 family (server.dll): file-scope dynamic initializers that register a tier0
// logging channel (name, register-tags callback, flags, severity, colour) and keep the id.
// src: str "DACGameRules"
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char *name, void (*registerTags)(LoggingChannelID_t), int flags, int severity, Color color);
void FUN_00095180(LoggingChannelID_t);
void FUN_00951ac0(LoggingChannelID_t);
extern Color g_Color0151e0;
LoggingChannelID_t LOG_0151e0 = LoggingSystem_RegisterLoggingChannel("DACGameRules", 0, 0, 2, g_Color0151e0);
LoggingChannelID_t LOG_015220 = LoggingSystem_RegisterLoggingChannel("DAC Combat Detailed Annotation", FUN_00095180, 0, 3, Color(0xc3, 0xa5, 0x6e, 0xff));
LoggingChannelID_t LOG_036e60 = LoggingSystem_RegisterLoggingChannel("DAC Server Networking", FUN_00095180, 0, 2, Color(0x8f, 0x8f, 0xbc, 0xff));
LoggingChannelID_t LOG_036ea0 = LoggingSystem_RegisterLoggingChannel("DAC Replay Recording", FUN_00095180, 0, 2, Color(0x8f, 0x8f, 0xbc, 0xff));
LoggingChannelID_t LOG_03cc10 = LoggingSystem_RegisterLoggingChannel("DACMatchSignout", FUN_00095180, 0, 2, Color(0x8f, 0x8f, 0xbc, 0xff));
extern Color g_Color0512e0;
static struct Reg0512e0 { Reg0512e0() { LoggingSystem_RegisterLoggingChannel("DeveloperVerbose", 0, 0, 2, g_Color0512e0); } } g_Reg0512e0;
static struct Reg0634e0 { Reg0634e0() { LoggingSystem_RegisterLoggingChannel("ClientMessages", 0, 0, 2, Color(0x49, 0xd5, 0xe4, 0xff)); } } g_Reg0634e0;
extern Color g_Color068580;
LoggingChannelID_t LOG_068580 = LoggingSystem_RegisterLoggingChannel("Console", 0, 0, 2, g_Color068580);
static struct Reg082800 { Reg082800() { LoggingSystem_RegisterLoggingChannel("EmitSound", 0, 0, 2, Color(0xc8, 0xa7, 0xf5, 0xff)); } } g_Reg082800;
extern Color g_Color082840;
static struct Reg082840 { Reg082840() { LoggingSystem_RegisterLoggingChannel("SndEmitterSystem", FUN_00951ac0, 1, 2, g_Color082840); } } g_Reg082840;
extern Color g_Color092e70;
LoggingChannelID_t LOG_092e70 = LoggingSystem_RegisterLoggingChannel("Entity Load Unserialize", FUN_00095180, 0, 2, g_Color092e70);
extern Color g_Color093200;
LoggingChannelID_t LOG_093200 = LoggingSystem_RegisterLoggingChannel("GCClient", 0, 0, 2, g_Color093200);
extern Color g_Color093240;
LoggingChannelID_t LOG_093240 = LoggingSystem_RegisterLoggingChannel("SOCache", 0, 0, 2, g_Color093240);
extern Color g_Color0947b0;
LoggingChannelID_t LOG_0947b0 = LoggingSystem_RegisterLoggingChannel("NavMesh", 0, 0, 2, g_Color0947b0);
LoggingChannelID_t LOG_094910 = LoggingSystem_RegisterLoggingChannel("RESPONSE_RULES", FUN_00095180, 0, 2, Color(0x65, 0xed, 0xc0, 0xff));
