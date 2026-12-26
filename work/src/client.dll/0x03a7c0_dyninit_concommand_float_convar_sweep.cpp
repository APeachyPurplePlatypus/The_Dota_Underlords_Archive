// FUN_03a7c0 / FUN_039ae0 families (client.dll): file-scope console command / float convar
// registrations, one object per observed constant combination.
// src: str "cl_ents"; str "cl_interp_all"; str "joyadvancedupdate"; str "thirdperson"
typedef void (*PFN)();
extern const char g_rdata[]; extern const char g_rdata2[]; extern void FnA(); extern void FnB(); extern void FnC();
class CCmdA { public: CCmdA(const char* n, PFN cb, const char* h, unsigned long long f, PFN comp); ~CCmdA(); };
class CCmdB { public: CCmdB(const char* n, PFN cb, const char* h, unsigned long long f, PFN comp); ~CCmdB(); };
class CVarF { public: CVarF(const char* n, const char* d, int f, const char* h, bool bMin, float fMin, bool bMax, float fMax, PFN cb); ~CVarF(); };
static CCmdA g_a0("cl_ents", FnA, "List client entities, sorted by spawn group", 8ull, FnB);
static CCmdA g_a1("cmd1", FnA, g_rdata, 0x80000000ull, 0);
static CCmdB g_b0("cmd2", FnA, "help2", 0x100004000ull, 0);
static CVarF g_f0("cv0", g_rdata, 0, g_rdata2, false, 0.0f, true, 1.5f, FnC);
static CVarF g_f1("cv1", g_rdata, 0, "help", false, 0.0f, false, 0.0f, FnC);
static CVarF g_f2("cv2", g_rdata, 0, "help", true, 0.0f, true, 1.5f, FnC);
