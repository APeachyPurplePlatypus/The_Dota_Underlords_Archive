// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (vtable client.dll:0xd365b0)
// The destructor client.dll:0x199830 calls CUtlRBTree::Purge of the map of shown notifications, client.dll:0x1b6f40.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructor client.dll:0x199720 calls the sized operator delete (0xacbeb0)
#include "source2/client_ui_panel_layouts.h"

CDAC_UI_NotificationContainer::~CDAC_UI_NotificationContainer() {}
