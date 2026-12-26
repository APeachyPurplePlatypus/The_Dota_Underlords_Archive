// src: RTTI (.?AVCGrid@panorama@@ in client.dll; panorama_panel2d.h CGrid::GetCurrentScrollPos @ 0xb9bd30, m_bDragging @ +0xa4)
// src: guess - CGrid::OnScrollEnded clears dragging state after querying scroll position (client.dll:0xb9b850, 37 B)
#include "source2/panorama_panel2d.h"

namespace panorama {

class CGridScrollEnd : public CGrid {
public:
    bool OnScrollEnded(); // client.dll:0xb9b850
};

bool CGridScrollEnd::OnScrollEnded() {
    GetCurrentScrollPos();
    GetCurrentScrollPos();
    m_bDragging = false;
    return true;
}

} // namespace panorama
