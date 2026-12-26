// src: str "SNDLVL_", "CSoundEmitterSystem:  Unknown sound level %s\n", "SoundLevel string appears to be a Volume level %f\n";
//      Source SDK 2013 SoundEmitterSystem/soundemittersystembase.cpp TextToSoundLevel (the name table
//      "SNDLVL_NONE", "SNDLVL_20dB", ... at client.dll:0x1092990 is the SDK's g_pSoundLevels)
// Sound-script "soundlevel" value to a soundlevel_t. This build ends the table with a {null, -1} entry and accepts
// two more spellings after the SDK ones: "<n>db" and a bare number of 20 or more.
// Callers: the two sound-script parsers client.dll:0x80acd6 and 0x80c2eb.
extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);              // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int count); // src: imp:tier0.dll!_V_strnicmp_fast
__declspec(dllimport) int V_atoi(const char* str);                                     // src: imp:tier0.dll!V_atoi
__declspec(dllimport) double V_atof(const char* str);                                  // src: imp:tier0.dll!V_atof
__declspec(dllimport) void Warning(const char* pMsg, ...);                             // src: imp:tier0.dll!Warning
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z
__declspec(dllimport) void DevMsg(const char* pMsg, ...);                                // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

// src: Source SDK public/soundflags.h (values used here)
enum soundlevel_t {
    SNDLVL_NONE = 0,
    SNDLVL_NORM = 75,
    SNDLVL_180dB = 180,
};

// src: Source SDK soundemittersystembase.cpp
struct SoundLevelLookup {
    const char* name;
    soundlevel_t level;
};
extern SoundLevelLookup g_pSoundLevels[]; // src: client.dll:0x1092990

// client.dll:0x80ab30 (289 B)
soundlevel_t TextToSoundLevel(const char* key)
{
    if (!key)
        return SNDLVL_NORM;

    SoundLevelLookup* entry = g_pSoundLevels;
    while (entry->name) {
        if (!V_stricmp_fast(key, entry->name))
            break;
        entry++;
    }
    if (entry->level > -1)
        return entry->level;

    if (!_V_strnicmp_fast(key, "SNDLVL_", 7)) {
        const char* val = key + 7;
        int sndlvl = V_atoi(val);
        if (sndlvl > 0 && sndlvl <= 180)
            return (soundlevel_t)sndlvl;
    }

    if (V_stristr_fast(key, "db"))
        return (soundlevel_t)V_atoi(key);

    float flLevel = (float)V_atof(key);
    if (flLevel <= 1.0f) {
        if (flLevel > 0.0f) {
            Warning("SoundLevel string appears to be a Volume level %f\n", flLevel);
            return SNDLVL_NORM;
        }
    } else if (flLevel >= 20.0f) {
        return (soundlevel_t)(int)flLevel;
    }

    DevMsg("CSoundEmitterSystem:  Unknown sound level %s\n", key);
    return SNDLVL_NORM;
}
