// client.dll 0x01f890 (1110 B): dynamic initializer of the per-status display table
//            (localization token, icon image, panel style class for each of the 14 unit statuses),
// client.dll 0xc72220 (101 B): its atexit destructor (14 elements of three CUtlStrings, members destroyed in reverse).
// src: str "status_no_health_bar", "#dac_status_stunned", "file://{images}/buffstatus/stunned.png", "status_stunned",
//      "statusNone"; FUN_01f890, FUN_c72220. Read by client.dll:0x2350d4 (lowest status index with a non-empty icon).
// Sibling single-column tables: work/src/client.dll/0x01f250_dyninit_StatusNames.cpp, 0x01f3d0_dyninit_StatusIcons.cpp.

// CUtlString::Set client.dll:0xbf7c40, CUtlString::FreeMemoryBlock client.dll:0xaf4d00 (inline destructor's callee).
#include "../../include/source2/tier1/utlstring.h"

// The element type has no name in the binary (no RTTI, not referenced by any other symbol), so it is left
// unnamed here; member names follow the string contents (localization token, image path, panel class).
struct {
    CUtlString m_strLocToken; // +0x00 src: str "#dac_status_stunned"
    CUtlString m_strIcon;     // +0x08 src: str "file://{images}/buffstatus/stunned.png"
    CUtlString m_strClass;    // +0x10 src: str "status_stunned"
} g_StatusDisplayInfo[14] = {
    { "", "", "status_no_health_bar" },
    { "", "", "status_banished" },
    { "", "", "status_sleep" },
    { "#dac_status_stunned", "file://{images}/buffstatus/stunned.png", "status_stunned" },
    { "#dac_status_hexed", "file://{images}/buffstatus/hexed.png", "status_hexed" },
    { "", "", "status_taunted" },
    { "", "", "status_fear" },
    { "", "", "status_charmed" },
    { "#dac_status_muted", "file://{images}/buffstatus/silenced.png", "status_muted" },
    { "#dac_status_silenced", "file://{images}/buffstatus/silenced.png", "statusSilenced" },
    { "#dac_status_rooted", "file://{images}/buffstatus/rooted.png", "statusRooted" },
    { "#dac_status_disarmed", "file://{images}/buffstatus/disarmed.png", "statusDisarmed" },
    { "#dac_status_break", "file://{images}/buffstatus/broken.png", "statusBreak" },
    { "", "", "statusNone" },
};
static_assert(sizeof(g_StatusDisplayInfo[0]) == 0x18, "status display entry size");
