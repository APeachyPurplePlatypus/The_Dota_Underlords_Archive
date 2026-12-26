// FUN_001820 family (client.dll), variant with the event name read from a global pointer.
// src: str "ClientUIStateChanged"
typedef void (*PFN)();
class CPanoramaEventReg;
extern void RegisterPanoramaEvent(CPanoramaEventReg* pThis, const char* pszName, int nFlags, bool bFlag,
    PFN pfn1, PFN pfn2, PFN pfn3, PFN pfn4, PFN pfn5, const char* pszA, const char* pszB, bool bLast);
extern const char g_szDefault[];
extern const char* g_pszEventName;
extern void FnA(); extern void FnB(); extern void FnC(); extern void FnD();

extern CPanoramaEventReg g_Ev0;
static struct Init0 { Init0() { RegisterPanoramaEvent(&g_Ev0, g_pszEventName, 0, false, FnA, FnB, FnC, 0, 0, g_szDefault, "hello", false); } } g_Init0;

extern CPanoramaEventReg g_Ev1;
static struct Init1 { Init1() { RegisterPanoramaEvent(&g_Ev1, g_pszEventName, 0, false, FnA, FnB, FnC, 0, 0, g_szDefault, "world", false); } } g_Init1;

extern CPanoramaEventReg g_Ev2;
static struct Init2 { Init2() { RegisterPanoramaEvent(&g_Ev2, g_pszEventName, 0, true, FnA, FnB, FnC, 0, 0, g_szDefault, "hello", false); } } g_Init2;

extern CPanoramaEventReg g_Ev3;
static struct Init3 { Init3() { RegisterPanoramaEvent(&g_Ev3, g_pszEventName, 0, true, FnA, FnB, FnC, 0, 0, g_szDefault, "world", false); } } g_Init3;

extern CPanoramaEventReg g_Ev4;
static struct Init4 { Init4() { RegisterPanoramaEvent(&g_Ev4, g_pszEventName, 1, false, FnA, FnB, 0, FnD, 0, g_szDefault, g_szDefault, false); } } g_Init4;

extern CPanoramaEventReg g_Ev5;
static struct Init5 { Init5() { RegisterPanoramaEvent(&g_Ev5, g_pszEventName, 1, true, FnA, FnB, 0, FnD, 0, g_szDefault, g_szDefault, false); } } g_Init5;

extern CPanoramaEventReg g_Ev6;
static struct Init6 { Init6() { RegisterPanoramaEvent(&g_Ev6, g_pszEventName, 1, true, FnA, FnB, 0, FnD, 0, "hello", "hello", false); } } g_Init6;

extern CPanoramaEventReg g_Ev7;
static struct Init7 { Init7() { RegisterPanoramaEvent(&g_Ev7, g_pszEventName, 1, true, FnA, FnB, 0, FnD, 0, "hello", "world", false); } } g_Init7;

extern CPanoramaEventReg g_Ev8;
static struct Init8 { Init8() { RegisterPanoramaEvent(&g_Ev8, g_pszEventName, 1, true, FnA, FnB, 0, 0, FnA, g_szDefault, g_szDefault, false); } } g_Init8;

extern CPanoramaEventReg g_Ev9;
static struct Init9 { Init9() { RegisterPanoramaEvent(&g_Ev9, g_pszEventName, 1, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init9;

extern CPanoramaEventReg g_Ev10;
static struct Init10 { Init10() { RegisterPanoramaEvent(&g_Ev10, g_pszEventName, 1, true, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init10;

extern CPanoramaEventReg g_Ev11;
static struct Init11 { Init11() { RegisterPanoramaEvent(&g_Ev11, "EvtX11", 1, true, FnA, FnB, 0, FnD, 0, "hello", "hello", false); } } g_Init11;

extern CPanoramaEventReg g_Ev12;
static struct Init12 { Init12() { RegisterPanoramaEvent(&g_Ev12, "EvtX12", 1, true, FnA, FnB, 0, FnD, 0, "hello", "world", false); } } g_Init12;

extern CPanoramaEventReg g_Ev13;
static struct Init13 { Init13() { RegisterPanoramaEvent(&g_Ev13, "EvtX13", 1, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init13;

extern CPanoramaEventReg g_Ev14;
static struct Init14 { Init14() { RegisterPanoramaEvent(&g_Ev14, "EvtX14", 1, true, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init14;

extern CPanoramaEventReg g_Ev15;
static struct Init15 { Init15() { RegisterPanoramaEvent(&g_Ev15, g_pszEventName, 2, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init15;

extern CPanoramaEventReg g_Ev16;
static struct Init16 { Init16() { RegisterPanoramaEvent(&g_Ev16, g_pszEventName, 2, false, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init16;

extern CPanoramaEventReg g_Ev17;
static struct Init17 { Init17() { RegisterPanoramaEvent(&g_Ev17, g_pszEventName, 2, false, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init17;

extern CPanoramaEventReg g_Ev18;
static struct Init18 { Init18() { RegisterPanoramaEvent(&g_Ev18, g_pszEventName, 2, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init18;

extern CPanoramaEventReg g_Ev19;
static struct Init19 { Init19() { RegisterPanoramaEvent(&g_Ev19, g_pszEventName, 2, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init19;

extern CPanoramaEventReg g_Ev20;
static struct Init20 { Init20() { RegisterPanoramaEvent(&g_Ev20, g_pszEventName, 2, true, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init20;

extern CPanoramaEventReg g_Ev21;
static struct Init21 { Init21() { RegisterPanoramaEvent(&g_Ev21, "EvtX21", 2, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init21;

extern CPanoramaEventReg g_Ev22;
static struct Init22 { Init22() { RegisterPanoramaEvent(&g_Ev22, "EvtX22", 2, true, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init22;

extern CPanoramaEventReg g_Ev23;
static struct Init23 { Init23() { RegisterPanoramaEvent(&g_Ev23, g_pszEventName, 3, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init23;

extern CPanoramaEventReg g_Ev24;
static struct Init24 { Init24() { RegisterPanoramaEvent(&g_Ev24, g_pszEventName, 3, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init24;

extern CPanoramaEventReg g_Ev25;
static struct Init25 { Init25() { RegisterPanoramaEvent(&g_Ev25, g_pszEventName, 3, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init25;

extern CPanoramaEventReg g_Ev26;
static struct Init26 { Init26() { RegisterPanoramaEvent(&g_Ev26, g_pszEventName, 3, true, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init26;

extern CPanoramaEventReg g_Ev27;
static struct Init27 { Init27() { RegisterPanoramaEvent(&g_Ev27, "EvtX27", 3, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init27;

extern CPanoramaEventReg g_Ev28;
static struct Init28 { Init28() { RegisterPanoramaEvent(&g_Ev28, "EvtX28", 3, true, FnA, FnB, 0, 0, 0, "hello", "world", false); } } g_Init28;

extern CPanoramaEventReg g_Ev29;
static struct Init29 { Init29() { RegisterPanoramaEvent(&g_Ev29, g_pszEventName, 4, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init29;

extern CPanoramaEventReg g_Ev30;
static struct Init30 { Init30() { RegisterPanoramaEvent(&g_Ev30, g_pszEventName, 4, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init30;

extern CPanoramaEventReg g_Ev31;
static struct Init31 { Init31() { RegisterPanoramaEvent(&g_Ev31, g_pszEventName, 5, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init31;
