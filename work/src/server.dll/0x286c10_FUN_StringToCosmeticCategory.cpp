// src: FUN_286c10; str "Title" ... "board_buddy" (cosmetic category names mapped to enum values; 0 = unknown)
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* a, const char* b);

int FUN_286c10(const char* pszName) {
    if (V_stricmp_fast(pszName, "Title") == 0) {
        return 1;
    }
    if (V_stricmp_fast(pszName, "Background") == 0) {
        return 2;
    }
    if (V_stricmp_fast(pszName, "Courier") == 0) {
        return 3;
    }
    if (V_stricmp_fast(pszName, "Map") == 0) {
        return 4;
    }
    if (V_stricmp_fast(pszName, "flag_base") == 0) {
        return 5;
    }
    if (V_stricmp_fast(pszName, "flag_image") == 0) {
        return 6;
    }
    if (V_stricmp_fast(pszName, "flag_shape") == 0) {
        return 7;
    }
    if (V_stricmp_fast(pszName, "chat_wheel") == 0) {
        return 8;
    }
    if (V_stricmp_fast(pszName, "yo") == 0) {
        return 9;
    }
    if (V_stricmp_fast(pszName, "profile_ring") == 0) {
        return 10;
    }
    if (V_stricmp_fast(pszName, "fireworks") == 0) {
        return 11;
    }
    if (V_stricmp_fast(pszName, "teleport") == 0) {
        return 12;
    }
    if (V_stricmp_fast(pszName, "kill_streak") == 0) {
        return 13;
    }
    if (V_stricmp_fast(pszName, "barricade_skin") == 0) {
        return 15;
    }
    if (V_stricmp_fast(pszName, "target_buddy_skin") == 0) {
        return 16;
    }
    if (V_stricmp_fast(pszName, "board_spray") == 0) {
        return 17;
    }
    if (V_stricmp_fast(pszName, "map_prop") == 0) {
        return 18;
    }
    if (V_stricmp_fast(pszName, "hero_skin") == 0) {
        return 19;
    }
    if (V_stricmp_fast(pszName, "wanted_poster") == 0) {
        return 20;
    }
    if (V_stricmp_fast(pszName, "wanted_poster_title") == 0) {
        return 23;
    }
    if (V_stricmp_fast(pszName, "underlord_damage_effect") == 0) {
        return 21;
    }
    if (V_stricmp_fast(pszName, "underlord_cosmetic") == 0) {
        return 22;
    }
    if (V_stricmp_fast(pszName, "streetfight_item") == 0) {
        return 24;
    }
    return V_stricmp_fast(pszName, "board_buddy") == 0 ? 25 : 0;
}
