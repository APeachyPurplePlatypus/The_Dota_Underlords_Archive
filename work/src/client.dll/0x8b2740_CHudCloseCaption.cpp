#include "source2/client_hud_element.h"

// src: RTTI - CHudCloseCaption vtable at 0xea1928. The complete destructor
// restores this vtable and tail-calls CHudElement::~CHudElement at 0x8b29cb.
class CHudCloseCaption : public CHudElement {
public:
    ~CHudCloseCaption() override; // client.dll 0x8b27a0
};

// src: guess - MSVC scalar deleting destructor, CHudCloseCaption slot 0.
// The sized delete argument gives the complete size including unmodeled members.
extern "C" CHudCloseCaption* HudCloseCaptionDeletingDestructor(CHudCloseCaption* caption, unsigned flags) {
    caption->CHudCloseCaption::~CHudCloseCaption();
    if (flags & 1) {
        if (!(flags & 4))
            CHudCloseCaption::operator delete(caption);
        else
            CHudCloseCaption::operator delete(caption, 0x118);
    }
    return caption;
}
