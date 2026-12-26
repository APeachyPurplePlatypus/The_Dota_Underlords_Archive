// Source 2 particles attachment-type string parser (GetAttachTypeFromString).
// src: str ("absorigin", "start_at_origin", "sao", "absorigin_follow", "follow_origin", "fo",
//           "customorigin", "start_at_customorigin", "saco", "customorigin_follow", "follow_customorigin", "fco");
//      imp:tier0.dll!V_stricmp_fast; server.dll:0xbcb840 (153 B) & client.dll:0xbca410 (153 B).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2).

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
}

// src: server.dll:0x1136300, 0x1136380, 0x1136400 (15 ParticleAttachment_t canonical/alias/short-alias tables)
extern const char* s_pAttachTypeNames[15];
extern const char* s_pAttachTypeAliases[15];
extern const char* s_pAttachTypeShortAliases[15];

// src: server.dll:0xbcb840 (153 B), client.dll:0xbca410 (153 B)
int GetAttachTypeFromString(const char* pszString) {
    if (!pszString || !pszString[0]) {
        return -1;
    }
    for (int i = 0; i < 15; ++i) {
        if (V_stricmp_fast(s_pAttachTypeNames[i], pszString) == 0) {
            return i;
        }
        if (V_stricmp_fast(s_pAttachTypeAliases[i], pszString) == 0) {
            return i;
        }
        if (V_stricmp_fast(s_pAttachTypeShortAliases[i], pszString) == 0) {
            return i;
        }
    }
    return -1;
}
