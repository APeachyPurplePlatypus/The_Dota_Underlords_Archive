// src: public Source SDK game/server/physobj.cpp CPhysBox::InputWake, InputSleep.
#include "source2/server_phys_box.h"

// server.dll:0x8d0bd0 (170 B)
void CPhysBox::InputWake(inputdata_t& inputdata) {
    if (VPhysicsGetObject(this))
        VPhysicsGetObject(this)->Wake();
}

// server.dll:0x8d0c80 (176 B)
void CPhysBox::InputSleep(inputdata_t& inputdata) {
    if (VPhysicsGetObject(this))
        VPhysicsGetObject(this)->SetAwake(false);
}
