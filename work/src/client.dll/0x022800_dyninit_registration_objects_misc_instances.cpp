// client.dll: file-scope registration objects (name, data/callback, help, flags) built by one of a few constructors,
// then FUN_c2e670(destructor) is registered. One static object per function; names are shipped addresses.
// src: str ""
typedef void (*PFN)();
// guess: ctor FUN_667bf0
class CRegistration_667bf0 { public: CRegistration_667bf0(); ~CRegistration_667bf0(); };
// guess: ctor FUN_adef30
class CRegistration_adef30 { public: CRegistration_adef30(); ~CRegistration_adef30(); };
// guess: ctor FUN_bf9050
class CRegistration_bf9050 { public: CRegistration_bf9050(const char*, PFN, const char*, int, unsigned long long); ~CRegistration_bf9050(); };
// guess: ctor FUN_bf9740
class CRegistration_bf9740 { public: CRegistration_bf9740(const char*); ~CRegistration_bf9740(); };
// guess: ctor FUN_c2c2e0
class CRegistration_c2c2e0 { public: CRegistration_c2c2e0(); ~CRegistration_c2c2e0(); };
// guess: ctor FUN_c2d47c
class CRegistration_c2d47c { public: CRegistration_c2d47c(); ~CRegistration_c2d47c(); };
extern void FUN_82aaf0();
static CRegistration_adef30 g_FUN_022800();
static CRegistration_667bf0 g_FUN_035ad0();
static CRegistration_bf9740 g_FUN_035cb0("host_timescale");
static CRegistration_bf9740 g_FUN_03e000("cl_skel_constraints_enable");
static CRegistration_bf9740 g_FUN_03e030("sv_skel_constraints_enable");
static CRegistration_bf9740 g_FUN_03e970("violence_hblood");
static CRegistration_bf9740 g_FUN_03e9a0("violence_hgibs");
static CRegistration_bf9740 g_FUN_03e9d0("violence_ablood");
static CRegistration_bf9740 g_FUN_03ea00("violence_agibs");
static CRegistration_bf9740 g_FUN_045320("voice_loopback");
static CRegistration_bf9050 g_FUN_04a350("thirdperson", FUN_82aaf0, "Switch to thirdperson camera.", 0x100004000, 0);
static CRegistration_c2c2e0 g_FUN_073ac0();
static CRegistration_c2d47c g_FUN_073b98();
static CRegistration_c2c2e0 g_FUN_073be0();
static CRegistration_c2c2e0 g_FUN_073c0c();
