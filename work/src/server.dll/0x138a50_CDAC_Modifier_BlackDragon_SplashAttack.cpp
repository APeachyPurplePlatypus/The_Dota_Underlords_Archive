// src: RTTI CDAC_Modifier_BlackDragon_SplashAttack
// server.dll RVA 0x138a50 (75 bytes)
//
// Fix: previous attempt declared an explicit `void* vftable;` member. Since the
// class is polymorphic (virtual InitFromKV), MSVC already inserts an implicit
// vftable pointer at +0x000, so the declared member occupied +0x008 and pushed
// every field 8 bytes too far (+0x848/+0x84c instead of +0x840/+0x844).
// Removed the explicit member; the implicit vftable now occupies +0x000.

class CDAC_ModifierKV; // opaque KV record; first arg of KV helper @ 0xbe0a50

// server.dll 0xbe0a50: int GetInt(CDAC_ModifierKV* kv, const char* name, int nDefault)
extern int CDAC_ModifierKV_GetInt(CDAC_ModifierKV* kv, const char* name, int nDefault);

class CDAC_Modifier {
public:
    // +0x000: implicit vftable pointer (class is polymorphic; never re-declare it).
    char m_state[0x838]; // +0x008 inherited modifier state block, ends at +0x840
};

class CDAC_Modifier_BlackDragon_SplashAttack : public CDAC_Modifier {
public:
    int splash_radius;          // +0x840
    int splash_damage_percent;  // +0x844

    virtual void InitFromKV(CDAC_ModifierKV* kv);
};

void CDAC_Modifier_BlackDragon_SplashAttack::InitFromKV(CDAC_ModifierKV* kv) {
    splash_radius         = CDAC_ModifierKV_GetInt(kv, "splash_radius", 0);
    splash_damage_percent = CDAC_ModifierKV_GetInt(kv, "splash_damage_percent", 0);
}
