// FUN_001820 family (client.dll), variant with the event name read from a global pointer.
// src: str "ClientUIStateChanged"
typedef void (*PFN)();
class CPanoramaEventReg;
extern void RegisterPanoramaEvent(CPanoramaEventReg* pThis, const char* pszName, int nFlags, bool bFlag,
    PFN pfn1, PFN pfn2, PFN pfn3, PFN pfn4, PFN pfn5, const char* pszA, const char* pszB, bool bLast);
extern const char g_szDefault[];
extern const char* g_pszEventName;
extern void FnA(); extern void FnB(); extern void FnC(); extern void FnD(); extern void FnE();
extern CPanoramaEventReg g_Ev0;
namespace { struct Init0 { Init0() { RegisterPanoramaEvent(&g_Ev0, g_pszEventName, 1, true, FnA, FnB, 0, 0, FnE, g_szDefault, g_szDefault, false); } } g_Init0; }
