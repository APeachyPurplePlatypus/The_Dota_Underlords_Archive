#pragma once
// src: public tier1/language.h and tier1/language.cpp (ELanguage, PchLanguageToELanguage, GetLanguageICUName); the table is
//      client.dll:0x10a2610 (29 entries of 0x38 bytes: "English", "english", "#GameUI_Language_English",
//      "#Valve_SelectLanguage_English", "en_US", "en", 0, 0x409)

enum ELanguage {
    k_Lang_None = -1,
    k_Lang_English = 0,
    k_Lang_MAX = 28,
};

struct Language_t {
    const char* m_pchName;                       // +0x00
    const char* m_pchShortName;                  // +0x08
    const char* m_pchVGUILocalizationName;       // +0x10
    const char* m_pchVGUILocalizationSelectName; // +0x18 guess: name
    const char* m_pchICUName;                    // +0x20
    const char* m_pchISOName;                    // +0x28 guess: name ("en", "es-419")
    ELanguage m_ELanguage;                       // +0x30
    int m_LanguageCodeID;                        // +0x34
};
static_assert(sizeof(Language_t) == 0x38, "Language_t size");

extern const Language_t s_LanguageNames[k_Lang_MAX + 1]; // src: client.dll:0x10a2610

// Expanded in client.dll:0x1d0f50.
inline ELanguage PchLanguageToELanguage(const char* pchShortName, ELanguage eDefault = k_Lang_English) {
    if (!pchShortName)
        return eDefault;
    for (int iLang = 0; iLang < sizeof(s_LanguageNames) / sizeof(s_LanguageNames[0]); ++iLang) {
        if (!V_stricmp_fast(pchShortName, s_LanguageNames[iLang].m_pchShortName))
            return s_LanguageNames[iLang].m_ELanguage;
    }
    return eDefault;
}

inline const char* GetLanguageShortName(ELanguage eLang) { // public SDK
    if (s_LanguageNames[eLang + 1].m_ELanguage == eLang)
        return s_LanguageNames[eLang + 1].m_pchShortName;
    return s_LanguageNames[0].m_pchShortName;
}

inline const char* GetLanguageVGUISelectName(ELanguage eLang) { // guess: name (GetLanguageVGUILocalization of the public source)
    if (s_LanguageNames[eLang + 1].m_ELanguage == eLang)
        return s_LanguageNames[eLang + 1].m_pchVGUILocalizationSelectName;
    return s_LanguageNames[0].m_pchVGUILocalizationSelectName;
}

// guess: name (GetLanguageICUName of the public source with the two-letter name).
inline const char* GetLanguageISOName(ELanguage eLang) {
    if (s_LanguageNames[eLang + 1].m_ELanguage == eLang)
        return s_LanguageNames[eLang + 1].m_pchISOName;
    return s_LanguageNames[0].m_pchISOName;
}
