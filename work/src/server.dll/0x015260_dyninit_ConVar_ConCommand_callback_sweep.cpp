// src: str "dac_ignore_staging_files" / "firetarget" / "load_master_item_schema" etc.
// file-scope registration objects (ConVar/ConCommand family); one instance per distinct
// flag / argument shape. FUN_015260 family (server.dll).
class CConVar { public:
  CConVar(const char* pszName, const char* pszDefault, int nFlags, const char* pszHelp, void (*pfnChange)());
  ~CConVar(); };
class CConVarF { public:
  CConVarF(const char* pszName, const char* pszDefault, int nFlags, const char* pszHelp,
           bool bHasMin, float flMin, bool bHasMax, float flMax);
  ~CConVarF(); };
class CConCommand { public:
  CConCommand(const char* pszName, void (*pfnCallback)(), const char* pszHelp,
              unsigned long long nFlags, void (*pfnComplete)());
  ~CConCommand(); };
class CConCommandE { public:
  CConCommandE(const char* pszName, void* pData, const char* pszHelp,
               unsigned long long nFlags, void* pCallback);
  ~CConCommandE(); };
extern const char g_szName[]; extern const char g_szDefault[]; extern const char g_szHelp[];
extern void Callback(); extern void Complete(); extern char g_Data; extern char g_Cb;
extern const float g_flMin; extern const float g_flMax;
extern const char* const g_pszNull;

static CConVar g_cv0(g_szName, g_szDefault, 0, g_szHelp, Complete);
static CConVar g_cv1(g_szName, g_szDefault, 8194, g_szHelp, Complete);
static CConVar g_cv2(g_szName, g_szDefault, 8192, g_szHelp, Complete);
static CConVar g_cv3(g_szName, g_szDefault, 524288, g_szHelp, Complete);
static CConVar g_cv4(g_szName, g_szDefault, 16384, g_szHelp, Complete);
static CConVar g_cv5(g_szName, g_szDefault, 16777344, g_szHelp, Complete);
static CConVar g_cv6(g_szName, g_szDefault, 8448, g_szHelp, Complete);
static CConVar g_cv7(g_szName, g_szDefault, 4096, g_szHelp, Complete);
static CConVar g_cv8(g_szName, g_szDefault, 256, g_szHelp, Complete);
static CConVar g_cv9(g_szName, g_szDefault, 2, g_szHelp, Complete);
static CConVar g_cv10(g_szName, g_szDefault, 4, g_szHelp, Complete);
static CConVar g_cv11(g_szName, g_szDefault, 32768, g_szHelp, Complete);
static CConVar g_cv12(g_szName, g_szDefault, 65536, g_szHelp, Complete);
static CConVar g_cv13(g_szName, g_szDefault, 262144, g_szHelp, Complete);
static CConVar g_cv14(g_szName, g_szDefault, 16386, g_szHelp, Complete);
static CConVar g_cv15(g_szName, g_szDefault, 8196, g_szHelp, Complete);
static CConCommand g_cc16(g_szName, Callback, g_szHelp, 0, Complete);
static CConCommand g_cd17(g_szName, Callback, 0, 0, 0);
static CConCommand g_ce18(g_szName, Callback, g_szHelp, 0, 0);
static CConCommand g_cf19(g_szName, Callback, 0, 0, Complete);
static CConCommand g_cc20(g_szName, Callback, g_szHelp, 268435456, Complete);
static CConCommand g_cd21(g_szName, Callback, 0, 268435456, 0);
static CConCommand g_ce22(g_szName, Callback, g_szHelp, 268435456, 0);
static CConCommand g_cf23(g_szName, Callback, 0, 268435456, Complete);
static CConCommand g_cc24(g_szName, Callback, g_szHelp, 16384, Complete);
static CConCommand g_cd25(g_szName, Callback, 0, 16384, 0);
static CConCommand g_ce26(g_szName, Callback, g_szHelp, 16384, 0);
static CConCommand g_cf27(g_szName, Callback, 0, 16384, Complete);
static CConCommand g_cc28(g_szName, Callback, g_szHelp, 16388, Complete);
static CConCommand g_cd29(g_szName, Callback, 0, 16388, 0);
static CConCommand g_ce30(g_szName, Callback, g_szHelp, 16388, 0);
static CConCommand g_cf31(g_szName, Callback, 0, 16388, Complete);
static CConCommand g_cc32(g_szName, Callback, g_szHelp, 16406, Complete);
static CConCommand g_cd33(g_szName, Callback, 0, 16406, 0);
static CConCommand g_ce34(g_szName, Callback, g_szHelp, 16406, 0);
static CConCommand g_cf35(g_szName, Callback, 0, 16406, Complete);
static CConCommand g_cc36(g_szName, Callback, g_szHelp, 16404, Complete);
static CConCommand g_cd37(g_szName, Callback, 0, 16404, 0);
static CConCommand g_ce38(g_szName, Callback, g_szHelp, 16404, 0);
static CConCommand g_cf39(g_szName, Callback, 0, 16404, Complete);
static CConCommand g_cc40(g_szName, Callback, g_szHelp, 1, Complete);
static CConCommand g_cd41(g_szName, Callback, 0, 1, 0);
static CConCommand g_ce42(g_szName, Callback, g_szHelp, 1, 0);
static CConCommand g_cf43(g_szName, Callback, 0, 1, Complete);
static CConCommand g_cc44(g_szName, Callback, g_szHelp, 2, Complete);
static CConCommand g_cd45(g_szName, Callback, 0, 2, 0);
static CConCommand g_ce46(g_szName, Callback, g_szHelp, 2, 0);
static CConCommand g_cf47(g_szName, Callback, 0, 2, Complete);
static CConCommand g_cc48(g_szName, Callback, g_szHelp, 4, Complete);
static CConCommand g_cd49(g_szName, Callback, 0, 4, 0);
static CConCommand g_ce50(g_szName, Callback, g_szHelp, 4, 0);
static CConCommand g_cf51(g_szName, Callback, 0, 4, Complete);
static CConCommand g_cc52(g_szName, Callback, g_szHelp, 16, Complete);
static CConCommand g_cd53(g_szName, Callback, 0, 16, 0);
static CConCommand g_ce54(g_szName, Callback, g_szHelp, 16, 0);
static CConCommand g_cf55(g_szName, Callback, 0, 16, Complete);
static CConCommand g_cc56(g_szName, Callback, g_szHelp, 256, Complete);
static CConCommand g_cd57(g_szName, Callback, 0, 256, 0);
static CConCommand g_ce58(g_szName, Callback, g_szHelp, 256, 0);
static CConCommand g_cf59(g_szName, Callback, 0, 256, Complete);
static CConCommand g_cc60(g_szName, Callback, g_szHelp, 16400, Complete);
static CConCommand g_cd61(g_szName, Callback, 0, 16400, 0);
static CConCommand g_ce62(g_szName, Callback, g_szHelp, 16400, 0);
static CConCommand g_cf63(g_szName, Callback, 0, 16400, Complete);
static CConCommand g_cc64(g_szName, Callback, g_szHelp, 16386, Complete);
static CConCommand g_cd65(g_szName, Callback, 0, 16386, 0);
static CConCommand g_ce66(g_szName, Callback, g_szHelp, 16386, 0);
static CConCommand g_cf67(g_szName, Callback, 0, 16386, Complete);
static CConCommand g_cc68(g_szName, Callback, g_szHelp, 16390, Complete);
static CConCommand g_cd69(g_szName, Callback, 0, 16390, 0);
static CConCommand g_ce70(g_szName, Callback, g_szHelp, 16390, 0);
static CConCommand g_cf71(g_szName, Callback, 0, 16390, Complete);
static CConCommand g_cc72(g_szName, Callback, g_szHelp, 16402, Complete);
static CConCommand g_cd73(g_szName, Callback, 0, 16402, 0);
static CConCommand g_ce74(g_szName, Callback, g_szHelp, 16402, 0);
static CConCommand g_cf75(g_szName, Callback, 0, 16402, Complete);
static CConCommandE g_e76(g_szName, &g_Data, g_szHelp, 134234112, &g_Cb);
static CConCommandE g_e77(g_szName, &g_Data, g_szHelp, 16384, &g_Cb);
static CConCommandE g_e78(g_szName, &g_Data, g_szHelp, 0, &g_Cb);
static CConCommandE g_e79(g_szName, &g_Data, g_szHelp, 16388, &g_Cb);
static CConVarF g_f80(g_szName, g_szDefault, 16810112, g_szHelp, true, g_flMin, true, g_flMax);
static CConVarF g_f81(g_szName, g_szDefault, 0, g_szHelp, true, 0.0f, true, g_flMax);
static CConVarF g_f82(g_szName, g_szDefault, 8192, g_szHelp, true, g_flMin, true, g_flMax);
static CConVarF g_f83(g_szName, g_szDefault, 24576, g_szHelp, true, g_flMin, false, 0.0f);
static CConVarF g_f84(g_szName, g_szDefault, 2, g_szHelp, true, 0.0f, true, g_flMax);
