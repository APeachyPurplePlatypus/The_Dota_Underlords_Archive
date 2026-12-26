// src: RTTI CDAC_UI_SettingsKeyBinder, client.dll:0x2029c0 (scalar deleting destructor)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_settings_panel.h"

CDAC_UI_SettingsKeyBinder::~CDAC_UI_SettingsKeyBinder() {
    EndKeyCapture();
}
