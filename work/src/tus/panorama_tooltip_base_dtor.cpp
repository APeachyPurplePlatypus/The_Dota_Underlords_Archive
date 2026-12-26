// src: RTTI (.?AVCUI_Tooltip_Base@@ @ client.dll:0xebb2f0, .?AVCTooltip@panorama@@ @ client.dll:0xcd3060);
//      disasm client.dll:0x21ef50 (scalar deleting dtor, 62 B, calls panorama::CTooltip::~CTooltip @ 0xb75b10).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include; keeps panorama_panel2d.h read-only).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_tooltip_base.h"

// p7 2026-11-29: the constructor is inline in the header now (it is expanded at every creator, e.g. client.dll:0x946c0b),
// so this file no longer emits the deleting destructor by itself. The destructor comes out byte-identical as a COMDAT of
// any creator; rebind spec for the 0x21ef50 row: work/cal/p7/rebind_tooltip_base_dtor_COORDINATOR.json.

