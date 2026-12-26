#pragma once
// Child-lookup forwarders for game UI panel constructors (client.dll), worker p8.
// guess: names and form.  The public panorama SDK has these as inline CPanel2D members returning the client panel
// (a REQUEST to add them to panorama/panel2d.h is posted in work/notes/shared-header-changes.md; when it lands the
// callers switch to the members and this file goes).  Evidence that a forwarder exists: the CDAC_UI_Underlord_Picker
// constructor (client 0x22b4a0) builds its CFmtStr id before it loads m_pPanel and keeps both ids of one loop pass
// in one temporary slot, which the two-line form written at the call site does not give.
#include "../../../include/source2/panorama_panel2d.h"

inline panorama::CPanel2D* FindChildInLayoutFileRequired(panorama::CPanel2D* pOwner, const char* pchID) {
    panorama::IUIPanel* pChild = pOwner->m_pPanel->FindChildInLayoutFileRequired(pchID);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}
inline panorama::CPanel2D* FindChildInLayoutFile(panorama::CPanel2D* pOwner, const char* pchID) {
    panorama::IUIPanel* pChild = pOwner->m_pPanel->FindChildInLayoutFile(pchID);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}
