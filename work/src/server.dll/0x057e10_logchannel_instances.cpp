// File-scope dynamic initializers that register tier0 logging channels (name, no tags callback, flags 0, severity 2, colour).
// Each LOG_<rva> id is the channel handle the engine keeps for later Log calls.
struct Color {
    unsigned char c[4];
    Color(int r, int g, int b, int a) { c[0] = r; c[1] = g; c[2] = b; c[3] = a; }
};
typedef int LoggingChannelID_t;
extern "C" __declspec(dllimport) LoggingChannelID_t LoggingSystem_RegisterLoggingChannel(
    const char *name, void (*registerTags)(LoggingChannelID_t), int flags, int severity, Color color);
// src: str "SpawnGroup"
LoggingChannelID_t LOG_057e10 = LoggingSystem_RegisterLoggingChannel("SpawnGroup", 0, 0, 2, Color(0x4b, 0xf5, 0x8a, 0xff));
// src: str "VScriptScripts"
LoggingChannelID_t LOG_057fb0 = LoggingSystem_RegisterLoggingChannel("VScriptScripts", 0, 0, 2, Color(0x4b, 0xf5, 0x8a, 0xff));
// src: str "SaveRestoreSyncIO"
LoggingChannelID_t LOG_062680 = LoggingSystem_RegisterLoggingChannel("SaveRestoreSyncIO", 0, 0, 2, Color(0xf4, 0xaa, 0xf1, 0xff));
// src: str "Elapsed"
LoggingChannelID_t LOG_0626c0 = LoggingSystem_RegisterLoggingChannel("Elapsed", 0, 0, 2, Color(0xf4, 0xaa, 0xf1, 0xff));
// src: str "SaveRestoreIO"
LoggingChannelID_t LOG_062de0 = LoggingSystem_RegisterLoggingChannel("SaveRestoreIO", 0, 0, 2, Color(0xf1, 0x4e, 0xd5, 0xff));
// src: str "SaveRestoreIOFiltered"
LoggingChannelID_t LOG_062e20 = LoggingSystem_RegisterLoggingChannel("SaveRestoreIOFiltered", 0, 0, 2, Color(0xb6, 0x9e, 0xfa, 0xff));
// src: str "GlobalState"
LoggingChannelID_t LOG_0639a0 = LoggingSystem_RegisterLoggingChannel("GlobalState", 0, 0, 2, Color(0xc5, 0xff, 0xa2, 0xff));
// src: str "Server"
LoggingChannelID_t LOG_06f190 = LoggingSystem_RegisterLoggingChannel("Server", 0, 0, 2, Color(0x96, 0xc8, 0xff, 0xff));
// src: str "ScenePrint"
LoggingChannelID_t LOG_080ea0 = LoggingSystem_RegisterLoggingChannel("ScenePrint", 0, 0, 2, Color(0xef, 0xe4, 0xb0, 0xff));
// src: str "Interpolation"
LoggingChannelID_t LOG_087df0 = LoggingSystem_RegisterLoggingChannel("Interpolation", 0, 0, 2, Color(0xff, 0xff, 0xff, 0xff));
// src: str "SaveRestore"
LoggingChannelID_t LOG_08fe50 = LoggingSystem_RegisterLoggingChannel("SaveRestore", 0, 0, 2, Color(0x64, 0xff, 0x00, 0xff));
// src: str "Entity System"
LoggingChannelID_t LOG_093020 = LoggingSystem_RegisterLoggingChannel("Entity System", 0, 0, 2, Color(0xfe, 0x88, 0x3a, 0xff));
