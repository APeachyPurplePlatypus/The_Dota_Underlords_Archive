// src: RTTI (.?AVCDAC_UI_Banner_Paintin@@ in client.dll:0x114fa0)
// Reconstructed CDAC_UI_Banner_Paintin::~CDAC_UI_Banner_Paintin.

// The shipped deleting destructor calls the out-of-line sized operator delete (client.dll:0x9b7f10),
// so this translation unit does not see the inline allocator overrides.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_ui_banner_paintin.h"

// client.dll:0x114fa0 (112 B)
CDAC_UI_Banner_Paintin::~CDAC_UI_Banner_Paintin() {
    if (m_pHeadlineAnim) {
        delete m_pHeadlineAnim;
    }
    if (m_pSubheadAnim) {
        delete m_pSubheadAnim;
    }
}
