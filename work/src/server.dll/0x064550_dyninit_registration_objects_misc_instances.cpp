// server.dll: file-scope registration objects (name, data/callback, help, flags) built by one of a few constructors,
// then FUN_c01700(destructor) is registered. One static object per function; names are shipped addresses.
// src: str "cl_skel_constraints_enable"
typedef void (*PFN)();
// guess: ctor FUN_bdb030
class CRegistration_bdb030 { public: CRegistration_bdb030(const char*); ~CRegistration_bdb030(); };
// guess: ctor FUN_c003dc
class CRegistration_c003dc { public: CRegistration_c003dc(); ~CRegistration_c003dc(); };
// guess: ctor FUN_c00a68
class CRegistration_c00a68 { public: CRegistration_c00a68(); ~CRegistration_c00a68(); };
static CRegistration_bdb030 g_FUN_064550("cl_skel_constraints_enable");
static CRegistration_bdb030 g_FUN_064580("sv_skel_constraints_enable");
static CRegistration_bdb030 g_FUN_064c00("violence_hblood");
static CRegistration_bdb030 g_FUN_064c30("violence_hgibs");
static CRegistration_bdb030 g_FUN_064c60("violence_ablood");
static CRegistration_bdb030 g_FUN_064c90("violence_agibs");
static CRegistration_c003dc g_FUN_095054();
static CRegistration_c00a68 g_FUN_09508c();
static CRegistration_c003dc g_FUN_0950d4();
static CRegistration_c003dc g_FUN_095100();
