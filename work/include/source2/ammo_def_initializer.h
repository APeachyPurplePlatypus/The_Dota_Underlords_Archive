#pragma once
// src: RTTI (.?AVCAmmoDefInitializer@@);
//      disasm server.dll:0x792c90 (28 B), client.dll:0x79ffc0 (28 B).
// Source 2 CAmmoDefInitializer shared header.

#include <stdint.h>

struct IAmmoDefInterface {
    virtual void v00();
    virtual void v01();
    virtual void Init(); // slot 2 (+0x10)
};

struct CAmmoDefSingleton : public IAmmoDefInterface {
    void v00() override;
    void v01() override;
    void Init() override;
};

extern CAmmoDefSingleton g_AmmoDefSingleton;

class CAmmoDefInitializer {
public:
    virtual bool Init();
};
