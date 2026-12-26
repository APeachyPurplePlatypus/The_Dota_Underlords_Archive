// client.dll: status-effect name / icon string tables with their atexit destructors (??__F: array destructor of CUtlString[14]).
// The shipped array destructor tests m_pString inline and calls the out-of-line CUtlString::FreeMemoryBlock (client.dll 0xaf4d00) only for non-null entries.
// src: str "#dac_status_stunned", FUN_01f250, str "file://{images}/buffstatus/stunned.png", FUN_01f3d0
#include "../../include/source2/tier1/utlstring.h"
CUtlString g_StatusNames[14] = {
    "", "", "", "#dac_status_stunned", "#dac_status_hexed", "", "", "",
    "#dac_status_muted", "#dac_status_silenced", "#dac_status_rooted", "#dac_status_disarmed", "#dac_status_break", "" };
CUtlString g_StatusIcons[14] = {
    "", "", "", "file://{images}/buffstatus/stunned.png", "file://{images}/buffstatus/hexed.png", "", "", "",
    "file://{images}/buffstatus/silenced.png", "file://{images}/buffstatus/silenced.png",
    "file://{images}/buffstatus/rooted.png", "file://{images}/buffstatus/disarmed.png",
    "file://{images}/buffstatus/broken.png", "" };
