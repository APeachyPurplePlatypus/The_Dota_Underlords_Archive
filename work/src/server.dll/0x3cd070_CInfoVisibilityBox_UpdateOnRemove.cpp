// src: RTTI - CInfoVisibilityBox, schema - m_bEnabled at +0x454.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_visibility_box.h"

// src: guess - disable the visibility box after base entity removal.
void CInfoVisibilityBox::UpdateOnRemove() {
    BaseEntityUpdateOnRemove(this);
    m_bEnabled = false;
}
