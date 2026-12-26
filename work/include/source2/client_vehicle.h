#pragma once
// src: public Source SDK 2013 public/IVehicle.h and game/client/iclientvehicle.h. The slots 1 to 3 and 13 are proven by the calls in
//      client.dll:0x7b4820 (GetPassengerRole +0x10, GetVehicleViewPosition +0x18, GetVehicleClipPlanes +0x68).

#include "client_entities.h"

class IClientVehicle {
public:
    virtual ~IClientVehicle();
    virtual C_BaseEntity* GetPassenger(int nRole = 0); // guess: position between two proven slots, public SDK order
    virtual int GetPassengerRole(C_BaseEntity* pPassenger);
    // Where does the passenger see from?
    virtual void GetVehicleViewPosition(int nRole, Vector* pOrigin, QAngle* pAngles, float* pFOV = nullptr);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    // Allows the vehicle to change the near clip plane
    virtual void GetVehicleClipPlanes(float& flZNear, float& flZFar) const; // slot 13
};
