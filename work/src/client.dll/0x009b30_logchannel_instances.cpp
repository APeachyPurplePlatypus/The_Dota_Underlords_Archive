// File-scope dynamic initializers that register tier0 logging channels (name, no tags callback, flags 0, severity 2, colour).
// Each LOG_<rva> id is the channel handle the engine keeps for later Log calls.
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char *name, void (*registerTags)(LoggingChannelID_t), int flags, int severity, Color color);
// src: str "DAC Play Controller"
LoggingChannelID_t LOG_009b30 = LoggingSystem_RegisterLoggingChannel("DAC Play Controller", 0, 0, 2, Color(0x55, 0xfa, 0xb4, 0xff));
// src: str "BuildCubemaps"
LoggingChannelID_t LOG_022310 = LoggingSystem_RegisterLoggingChannel("BuildCubemaps", 0, 0, 2, Color(0xff, 0x64, 0x00, 0xff));
// src: str "Entity Dump"
LoggingChannelID_t LOG_027630 = LoggingSystem_RegisterLoggingChannel("Entity Dump", 0, 0, 2, Color(0xf5, 0xb7, 0xec, 0xff));
// src: str "SpawnGroup"
LoggingChannelID_t LOG_0286f0 = LoggingSystem_RegisterLoggingChannel("SpawnGroup", 0, 0, 2, Color(0x4b, 0xf5, 0x8a, 0xff));
// src: str "VScriptScripts"
LoggingChannelID_t LOG_028890 = LoggingSystem_RegisterLoggingChannel("VScriptScripts", 0, 0, 2, Color(0x4b, 0xf5, 0x8a, 0xff));
// src: str "SaveRestoreSyncIO"
LoggingChannelID_t LOG_03a030 = LoggingSystem_RegisterLoggingChannel("SaveRestoreSyncIO", 0, 0, 2, Color(0xf4, 0xaa, 0xf1, 0xff));
// src: str "Elapsed"
LoggingChannelID_t LOG_03a070 = LoggingSystem_RegisterLoggingChannel("Elapsed", 0, 0, 2, Color(0xf4, 0xaa, 0xf1, 0xff));
// src: str "SaveRestoreIO"
LoggingChannelID_t LOG_03a5a0 = LoggingSystem_RegisterLoggingChannel("SaveRestoreIO", 0, 0, 2, Color(0xf1, 0x4e, 0xd5, 0xff));
// src: str "SaveRestoreIOFiltered"
LoggingChannelID_t LOG_03a5e0 = LoggingSystem_RegisterLoggingChannel("SaveRestoreIOFiltered", 0, 0, 2, Color(0xb6, 0x9e, 0xfa, 0xff));
// src: str "UserMessages"
LoggingChannelID_t LOG_03aa90 = LoggingSystem_RegisterLoggingChannel("UserMessages", 0, 0, 2, Color(0xf5, 0x54, 0x78, 0xff));
// src: str "Client"
LoggingChannelID_t LOG_046820 = LoggingSystem_RegisterLoggingChannel("Client", 0, 0, 2, Color(0xb4, 0xff, 0x00, 0xff));
// src: str "Prediction"
LoggingChannelID_t LOG_0528a0 = LoggingSystem_RegisterLoggingChannel("Prediction", 0, 0, 2, Color(0xda, 0xf8, 0x74, 0xff));
// src: str "ScenePrint"
LoggingChannelID_t LOG_054b90 = LoggingSystem_RegisterLoggingChannel("ScenePrint", 0, 0, 2, Color(0xef, 0xe4, 0xb0, 0xff));
// src: str "Interpolation"
LoggingChannelID_t LOG_05a860 = LoggingSystem_RegisterLoggingChannel("Interpolation", 0, 0, 2, Color(0xff, 0xff, 0xff, 0xff));
// src: str "SaveRestore"
LoggingChannelID_t LOG_0618a0 = LoggingSystem_RegisterLoggingChannel("SaveRestore", 0, 0, 2, Color(0x64, 0xff, 0x00, 0xff));
// src: str "Entity System"
LoggingChannelID_t LOG_063460 = LoggingSystem_RegisterLoggingChannel("Entity System", 0, 0, 2, Color(0xfe, 0x88, 0x3a, 0xff));
