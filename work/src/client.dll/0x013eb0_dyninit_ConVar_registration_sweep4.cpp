// FUN_0013eb0 / FUN_01c6c0 / FUN_041860 families (client.dll): file-scope convar registrations whose
// constructor takes (name, default, flags, help[, callback | min/max]); one object per observed
// constant combination, the immediates (flags, min/max presence) being the only variation.
// src: str "dac_invisible_mode"; str "dota_max_videomode_matches"; str "vr_fakevr_lockhands"
typedef void (*PFN)();
extern const char g_rdata[]; extern const char g_data[]; extern void FnCb();
class CVarB { public: CVarB(const char* n, const char* d, int f, const char* h, PFN cb); ~CVarB(); };
class CVarC { public: CVarC(const char* n, const char* d, int f, const char* h, bool bMin, float fMin, bool bMax, float fMax); ~CVarC(); };
class CVarD { public: CVarD(const char* n, const char* d, int f, const char* h); ~CVarD(); };
class CVarE { public: CVarE(const char* n, const char* d, int f); ~CVarE(); };

static CVarB g_cv0("dac_invisible_mode", g_rdata, 128, "Appear offline on Steam while playing", FnCb);
static CVarE g_cv1("c1", (const char*)0, 2);
static CVarC g_cv2("c2", g_rdata, 0, "s1002", true, 1.5f, true, 2.5f);
static CVarC g_cv3("c3", g_rdata, 128, "s1003", true, 1.5f, true, 2.5f);
static CVarC g_cv4("c4", "s4", 0, "s1004", true, 1.5f, true, 2.5f);
static CVarD g_cv5("c5", (const char*)0, 0, "s1005");
static CVarC g_cv6("c6", g_rdata, 128, "s1006", true, 0.0f, false, 0.0f);
static CVarE g_cv7("c7", (const char*)0, 128);
static CVarC g_cv8("c8", "s8", 128, "s1008", true, 1.5f, true, 2.5f);
static CVarE g_cv9("c9", "s9", 514);
static CVarB g_cv10("c10", g_rdata, 136, "s1010", FnCb);
static CVarC g_cv11("c11", g_rdata, 8388608, "s1011", true, 0.0f, true, 2.5f);
static CVarD g_cv12("c12", "s12", 512, "s1012");
static CVarC g_cv13("c13", "s13", 512, "s1013", true, 0.0f, true, 2.5f);
static CVarB g_cv14("c14", g_rdata, 131088, "s1014", FnCb);
static CVarB g_cv15("c15", g_rdata, 16810112, "s1015", FnCb);
static CVarD g_cv16("c16", "s16", 32896, "s1016");
static CVarC g_cv17("c17", "s17", 128, "s1017", true, 0.0f, false, 0.0f);
static CVarC g_cv18("c18", g_rdata, 128, "s1018", true, 1.5f, false, 0.0f);
static CVarC g_cv19("c19", g_rdata, 128, "s1019", true, 0.0f, true, 2.5f);
static CVarD g_cv20("c20", g_rdata, 4227712, "s1020");
static CVarD g_cv21("c21", g_rdata, 2147483656, "s1021");
static CVarD g_cv22("c22", "s22", 16896, "s1022");
static CVarE g_cv23("c23", g_rdata, 20480);
static CVarD g_cv24("c24", g_rdata, 2147483776, "s1024");
static CVarC g_cv25("c25", "s25", 128, g_rdata, true, 0.0f, true, 2.5f);
static CVarD g_cv26("c26", g_rdata, 16777856, "s1026");
static CVarD g_cv27("c27", g_rdata, 16777344, "s1027");
