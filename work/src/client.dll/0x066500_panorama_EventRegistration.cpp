// src: str ("DACUnderlordPlayMonologue", client.dll:0x01e940 [100 B, 13 twins], 0x066500 [96 B, 22 twins], 0x067a50 [101 B, 19 twins])
// Panorama UI event static registration dynamic initializers calling client.dll:0xaf5a50.
// Compiler: MSVC 14.29 (`--profile valve`)

class CUIEventRegistration {
public:
    CUIEventRegistration(const char* pszEventName, int nArgCount, bool bPanelEvent,
                         void (*pfn1)(), void (*pfn2)(), void (*pfn3)(),
                         void (*pfn4)(), void (*pfn5)(),
                         const char* pszDesc, const char* pszArgNames, bool bFlag);
};

extern const char* g_pszEventName_066500;
extern const char* g_pszEventName_067a50;
extern const char g_szEmpty[];

void EventCallback1();
void EventCallback2();
void EventCallback3();

// client.dll:0x066500 (96 B): pointer event name, 2 args, bPanelEvent=true, 2 callbacks
static CUIEventRegistration s_Reg_066500(
    g_pszEventName_066500, 2, true,
    &EventCallback1, &EventCallback2, nullptr, nullptr, nullptr,
    g_szEmpty, g_szEmpty, false);

// client.dll:0x067a50 (101 B): null/pointer event name, 1 arg, bPanelEvent=false, callbacks at slots 1, 2, 4
static CUIEventRegistration s_Reg_067a50(
    g_pszEventName_067a50, 1, false,
    &EventCallback1, &EventCallback2, nullptr, &EventCallback3, nullptr,
    g_szEmpty, g_szEmpty, false);

// client.dll:0x01e940 (100 B): literal event name ("DACUnderlordPlayMonologue"), 0 args, bPanelEvent=false, 3 callbacks
static CUIEventRegistration s_Reg_01e940(
    "DACUnderlordPlayMonologue", 0, false,
    &EventCallback1, &EventCallback2, &EventCallback3, nullptr, nullptr,
    g_szEmpty, g_szEmpty, false);

// client.dll:0x001820 (94 B): literal event name ("ClientUIStateChanged"), 2 args, bPanelEvent=false, 2 callbacks
static CUIEventRegistration s_Reg_001820(
    "ClientUIStateChanged", 2, false,
    &EventCallback1, &EventCallback2, nullptr, nullptr, nullptr,
    g_szEmpty, g_szEmpty, false);

// client.dll:0x002dd0 (100 B): literal event name ("DACCarouselChanged"), 0 args, bPanelEvent=true, 3 callbacks
static CUIEventRegistration s_Reg_002dd0(
    "DACCarouselChanged", 0, true,
    &EventCallback1, &EventCallback2, &EventCallback3, nullptr, nullptr,
    g_szEmpty, g_szEmpty, false);
