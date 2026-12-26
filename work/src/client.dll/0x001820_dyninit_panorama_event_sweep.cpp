// FUN_001820 family (client.dll): file-scope dynamic initializers that register a panorama
// event (name, flags, flag, handlers..., defaults) into a static event descriptor.
// src: str "ClientUIStateChanged"
typedef void (*PFN)();
class CPanoramaEventReg;
extern void RegisterPanoramaEvent(CPanoramaEventReg* pThis, const char* pszName, int nFlags, bool bFlag,
    PFN pfn1, PFN pfn2, PFN pfn3, PFN pfn4, PFN pfn5, const char* pszA, const char* pszB, bool bLast);
extern const char g_szDefault[];
extern void FnA(); extern void FnB(); extern void FnC(); extern void FnD();

extern CPanoramaEventReg g_Ev0;
namespace { struct Init0 { Init0() { RegisterPanoramaEvent(&g_Ev0, "Evt0", 0, false, FnA, FnB, FnC, 0, 0, g_szDefault, g_szDefault, false); } } g_Init0; }

extern CPanoramaEventReg g_Ev1;
namespace { struct Init1 { Init1() { RegisterPanoramaEvent(&g_Ev1, "Evt1", 0, true, FnA, FnB, FnC, 0, 0, g_szDefault, g_szDefault, false); } } g_Init1; }

extern CPanoramaEventReg g_Ev2;
namespace { struct Init2 { Init2() { RegisterPanoramaEvent(&g_Ev2, "Evt2", 0, true, FnA, FnB, FnC, 0, 0, g_szDefault, "hello", false); } } g_Init2; }

extern CPanoramaEventReg g_Ev3;
namespace { struct Init3 { Init3() { RegisterPanoramaEvent(&g_Ev3, "Evt3", 1, false, FnA, FnB, 0, FnD, 0, g_szDefault, g_szDefault, false); } } g_Init3; }

extern CPanoramaEventReg g_Ev4;
namespace { struct Init4 { Init4() { RegisterPanoramaEvent(&g_Ev4, "Evt4", 1, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init4; }

extern CPanoramaEventReg g_Ev5;
namespace { struct Init5 { Init5() { RegisterPanoramaEvent(&g_Ev5, "Evt5", 1, true, FnA, FnB, 0, FnD, 0, g_szDefault, g_szDefault, false); } } g_Init5; }

extern CPanoramaEventReg g_Ev6;
namespace { struct Init6 { Init6() { RegisterPanoramaEvent(&g_Ev6, "Evt6", 1, true, FnA, FnB, 0, FnD, 0, "hello", "hello", false); } } g_Init6; }

extern CPanoramaEventReg g_Ev7;
namespace { struct Init7 { Init7() { RegisterPanoramaEvent(&g_Ev7, "Evt7", 1, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init7; }

extern CPanoramaEventReg g_Ev8;
namespace { struct Init8 { Init8() { RegisterPanoramaEvent(&g_Ev8, "Evt8", 1, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init8; }

extern CPanoramaEventReg g_Ev9;
namespace { struct Init9 { Init9() { RegisterPanoramaEvent(&g_Ev9, "Evt9", 2, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init9; }

extern CPanoramaEventReg g_Ev10;
namespace { struct Init10 { Init10() { RegisterPanoramaEvent(&g_Ev10, "Evt10", 2, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init10; }

extern CPanoramaEventReg g_Ev11;
namespace { struct Init11 { Init11() { RegisterPanoramaEvent(&g_Ev11, "Evt11", 2, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init11; }

extern CPanoramaEventReg g_Ev12;
namespace { struct Init12 { Init12() { RegisterPanoramaEvent(&g_Ev12, "Evt12", 3, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init12; }

extern CPanoramaEventReg g_Ev13;
namespace { struct Init13 { Init13() { RegisterPanoramaEvent(&g_Ev13, "Evt13", 3, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init13; }

extern CPanoramaEventReg g_Ev14;
namespace { struct Init14 { Init14() { RegisterPanoramaEvent(&g_Ev14, "Evt14", 3, true, FnA, FnB, 0, 0, 0, "hello", "hello", false); } } g_Init14; }

extern CPanoramaEventReg g_Ev15;
namespace { struct Init15 { Init15() { RegisterPanoramaEvent(&g_Ev15, "Evt15", 4, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init15; }

extern CPanoramaEventReg g_Ev16;
namespace { struct Init16 { Init16() { RegisterPanoramaEvent(&g_Ev16, "Evt16", 4, true, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init16; }

extern CPanoramaEventReg g_Ev17;
namespace { struct Init17 { Init17() { RegisterPanoramaEvent(&g_Ev17, "Evt17", 5, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init17; }

extern CPanoramaEventReg g_Ev18;
namespace { struct Init18 { Init18() { RegisterPanoramaEvent(&g_Ev18, "Evt18", 6, false, FnA, FnB, 0, 0, 0, g_szDefault, g_szDefault, false); } } g_Init18; }
