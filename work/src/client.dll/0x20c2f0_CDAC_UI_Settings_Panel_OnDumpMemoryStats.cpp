#include "source2/client_ui_settings_panel.h"
#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/fmtstr.h"

// src: imp:tier0.dll!Plat_MessageBox
extern "C" __declspec(dllimport) void Plat_MessageBox(const char* title, const char* message);

// src: str "DACDumpMemoryStats", client.dll:0x20c2f0
bool CDAC_UI_Settings_Panel::OnDumpMemoryStats()
{
    static unsigned int nextDumpNumber = 0;
    CFmtStr fileBase("secretbutton%u", nextDumpNumber++);
    g_pMemAlloc->DumpStatsFileBase(fileBase);
    Plat_MessageBox("Dumped Memory Stats", fileBase);
    return true;
}
