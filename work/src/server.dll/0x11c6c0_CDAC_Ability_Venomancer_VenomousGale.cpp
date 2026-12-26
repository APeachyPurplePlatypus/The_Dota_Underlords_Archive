// src: RTTI CDAC_Ability_Venomancer_VenomousGale
#include <cstdint>

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

struct CSpecialValue { uint64_t unk00; uint64_t unk08; uint64_t unk10; };

uint32_t MurmurHash2(const char* str, uint32_t seed);
void*    LookupSpecialKey(void* kv, SpecialKey* key, int* outIndex);
void     ReadSpecialValue_20f080(CSpecialValue* dst, void* src);  // rva 0x20f080
void     ReadSpecialValue_20f210(CSpecialValue* dst, void* src);  // rva 0x20f210

extern bool g_bStringTokenRegistration;
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int flags, bool bCaseSensitive);

class CSpecialBase {
public:
    virtual void Unk_0(); virtual void Unk_1(); virtual void Unk_2(); virtual void Unk_3(); virtual void Unk_4(); virtual void Unk_5(); virtual void Unk_6(); virtual void Unk_7(); virtual void Unk_8(); virtual void Unk_9(); virtual void Unk_10(); virtual void Unk_11(); virtual void Unk_12(); virtual void Unk_13(); virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18(); virtual void Unk_19(); virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23(); virtual void Unk_24(); virtual void Unk_25(); virtual void Unk_26(); virtual void Unk_27(); virtual void Unk_28(); virtual void Unk_29(); virtual void Unk_30(); virtual void Unk_31(); virtual void Unk_32(); virtual void Unk_33(); virtual void Unk_34(); virtual void Unk_35(); virtual void Unk_36(); virtual void Unk_37(); virtual void Unk_38(); virtual void Unk_39(); virtual void Unk_40(); virtual void Unk_41(); virtual void Unk_42(); virtual void Unk_43(); virtual void Unk_44(); virtual void Unk_45(); virtual void Unk_46(); virtual void Unk_47(); virtual void Unk_48(); virtual void Unk_49(); virtual void Unk_50(); virtual void Unk_51(); virtual void Unk_52(); virtual void Unk_53(); virtual void Unk_54(); virtual void Unk_55(); virtual void Unk_56(); virtual void Unk_57(); virtual void Unk_58(); virtual void Unk_59(); virtual void Unk_60(); virtual void Unk_61(); virtual void Unk_62(); virtual void Unk_63(); virtual void Unk_64(); virtual void Unk_65(); virtual void Unk_66(); virtual void Unk_67(); virtual void Unk_68(); virtual void Unk_69(); virtual void Unk_70(); virtual void Unk_71(); virtual void Unk_72(); virtual void Unk_73(); virtual void Unk_74(); virtual void Unk_75(); virtual void Unk_76(); virtual void Unk_77(); virtual void Unk_78(); virtual void Unk_79(); virtual void Unk_80(); virtual void Unk_81(); virtual void Unk_82(); virtual void Unk_83(); virtual void Unk_84(); virtual void Unk_85(); virtual void Unk_86(); virtual void Unk_87(); virtual void Unk_88(); virtual void Unk_89(); virtual void Unk_90(); virtual void Unk_91(); virtual void Unk_92(); virtual void Unk_93(); virtual void Unk_94(); virtual void Unk_95(); virtual void Unk_96(); virtual void Unk_97(); virtual void Unk_98(); virtual void Unk_99(); virtual void Unk_100(); virtual void Unk_101(); virtual void Unk_102(); virtual void Unk_103(); virtual void Unk_104(); virtual void Unk_105(); virtual void Unk_106(); virtual void Unk_107(); virtual void Unk_108(); virtual void Unk_109(); virtual void Unk_110(); virtual void Unk_111(); virtual void Unk_112(); virtual void Unk_113(); virtual void Unk_114(); virtual void Unk_115(); virtual void Unk_116(); virtual void Unk_117(); virtual void Unk_118(); virtual void Unk_119(); virtual void Unk_120(); virtual void Unk_121(); virtual void Unk_122(); virtual void Unk_123(); virtual void Unk_124(); virtual void Unk_125(); virtual void Unk_126(); virtual void Unk_127(); virtual void Unk_128(); virtual void Unk_129(); virtual void Unk_130(); virtual void Unk_131(); virtual void Unk_132(); virtual void Unk_133(); virtual void Unk_134(); virtual void Unk_135(); virtual void Unk_136(); virtual void Unk_137(); virtual void Unk_138(); virtual void Unk_139(); virtual void Unk_140(); virtual void Unk_141(); virtual void Unk_142(); virtual void Unk_143(); virtual void Unk_144(); virtual void Unk_145(); virtual void Unk_146(); virtual void Unk_147(); virtual void Unk_148(); virtual void Unk_149(); virtual void Unk_150(); virtual void Unk_151(); virtual void Unk_152(); virtual void Unk_153(); virtual void Unk_154(); virtual void Unk_155(); virtual void Unk_156(); virtual void Unk_157(); virtual void Unk_158(); virtual void Unk_159(); virtual void Unk_160(); virtual void Unk_161(); virtual void Unk_162(); virtual void Unk_163(); virtual void Unk_164(); virtual void Unk_165(); virtual void Unk_166(); virtual void Unk_167(); virtual void Unk_168(); virtual void Unk_169(); virtual void Unk_170(); virtual void Unk_171(); virtual void Unk_172(); virtual void Unk_173(); virtual void Unk_174(); virtual void Unk_175(); virtual void Unk_176(); virtual void Unk_177(); virtual void Unk_178(); virtual void Unk_179(); virtual void Unk_180(); virtual void Unk_181(); virtual void Unk_182(); virtual void Unk_183(); virtual void Unk_184(); virtual void Unk_185(); virtual void Unk_186(); virtual void Unk_187(); virtual void Unk_188(); virtual void Unk_189(); virtual void Unk_190(); virtual void Unk_191(); virtual void Unk_192(); virtual void Unk_193(); virtual void Unk_194(); virtual void Unk_195(); virtual void Unk_196(); virtual void Unk_197(); virtual void Unk_198(); virtual void Unk_199(); virtual void Unk_200(); virtual void Unk_201(); virtual void Unk_202(); virtual void Unk_203(); virtual void Unk_204(); virtual void Unk_205(); virtual void Unk_206(); virtual void Unk_207(); virtual void Unk_208(); virtual void Unk_209(); virtual void Unk_210(); virtual void Unk_211(); virtual void Unk_212(); virtual void Unk_213(); virtual void Unk_214(); virtual void Unk_215(); virtual void Unk_216(); virtual void Unk_217(); virtual void Unk_218(); virtual void Unk_219(); virtual void Unk_220(); virtual void Unk_221(); virtual void Unk_222(); virtual void Unk_223(); virtual void Unk_224(); virtual void Unk_225(); virtual void Unk_226(); virtual void Unk_227(); virtual void Unk_228(); virtual void Unk_229(); virtual void Unk_230(); virtual void Unk_231(); virtual void Unk_232(); virtual void Unk_233(); virtual void Unk_234(); virtual void Unk_235(); virtual void Unk_236(); virtual void Unk_237(); virtual void Unk_238(); virtual void Unk_239(); virtual void Unk_240(); virtual void Unk_241(); virtual void Unk_242(); virtual void Unk_243(); virtual void Unk_244(); virtual void Unk_245(); virtual void Unk_246(); virtual void Unk_247(); virtual void Unk_248(); virtual void Unk_249(); virtual void Unk_250(); virtual void Unk_251(); virtual void Unk_252(); virtual void Unk_253(); virtual void Unk_254(); virtual void Unk_255(); virtual void Unk_256(); virtual void Unk_257(); virtual void Unk_258(); virtual void Unk_259(); virtual void Unk_260(); virtual void Unk_261(); virtual void* GetSpecialKV();
    uint64_t unk8; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8; uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530;
    void OnSpawnBase(); // FUN_c9570
};

class CDAC_Ability_Venomancer_VenomousGale : public CSpecialBase {
public:
    CSpecialValue m_sv538; CSpecialValue m_sv550; CSpecialValue m_sv568; CSpecialValue m_sv580; CSpecialValue m_sv598; CSpecialValue m_sv5b0; CSpecialValue m_sv5c8; CSpecialValue m_sv5e0; CSpecialValue m_sv5f8; CSpecialValue m_sv610; int m_n628;
    void OnSpawn();
};

void CDAC_Ability_Venomancer_VenomousGale::OnSpawn()
{
    OnSpawnBase();

    if (void* kv = GetSpecialKV()) {
        const char* name = "projectile_damage";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv538, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "tick_damage";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv550, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "tick_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f080(&m_sv568, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "tick_interval";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f080(&m_sv580, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "movement_slow";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv598, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "attack_slow";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv5b0, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "ability_range";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv5c8, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "projectile_width";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv5e0, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "projectile_range";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv5f8, r);
    }

    if (void* kv = GetSpecialKV()) {
        const char* name = "projectile_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_sv610, r);
    }

    m_n628 = 0xbf800000;
}
