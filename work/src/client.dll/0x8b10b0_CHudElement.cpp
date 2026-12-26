// src: RTTI (.?AVCHudElement@@ in client.dll:0x8b10b0)
// Reconstructed CHudElement scalar deleting destructor.

#include "../../include/source2/client_hud_element.h"

namespace HudElementVtable {
template <typename T>
T* Emit() {
    return new T;
}
template CHudElement* Emit<CHudElement>();
} // namespace HudElementVtable
