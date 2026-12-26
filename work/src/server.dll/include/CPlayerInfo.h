#pragma once
// src: RTTI (.?AVCPlayerInfo@@, .?AVIPlayerInfo@@, .?AVIBotController@@ in server.dll, COLs 0x100dc30 / 0x100dd80);
//      schema (work/schemas/server.dll.json CPlayerInfo: sizeof 0x18, m_pParent +0x10);
//      sdk2013 (public/game/server/iplayerinfo.h virtual order; slots here confirmed by vtable 0xe5e370 with the leading destructor).
// Class header shared by the CPlayerInfo method sources. Reads server_entities.h read-only.

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

// src: sdk2013 IPlayerInfo; vtable server.dll:0xe5e370
class IPlayerInfo {
public:
    virtual ~IPlayerInfo();                                // slot 0 (0x445a8c)
    virtual const char* GetName();                         // slot 1 (0x8f3e40)
    virtual int GetUserID();                               // slot 2 (0x8f3e50)
    virtual const char* GetNetworkIDString();              // slot 3 (0x8f3e80)
    virtual void Unk_4(); virtual void Unk_5(); virtual void Unk_6(); virtual void Unk_7();
    virtual void Unk_8(); virtual void Unk_9(); virtual void Unk_10(); virtual void Unk_11();
    virtual void Unk_12(); virtual void Unk_13(); virtual void Unk_14();
    virtual Vector GetAbsOrigin();                         // slot 15 (0x8f3f90)
    virtual QAngle GetAbsAngles();                         // slot 16 (0x8f3fe0)
    virtual Vector GetPlayerMins();                        // slot 17 (0x8f4030)
    virtual Vector GetPlayerMaxs();                        // slot 18 (0x8f4050)
    virtual void Unk_19();
    virtual const char* GetModelName();                    // slot 20 (0x8f40f0)
    virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23();
};

// src: RTTI IBotController; vtable server.dll:0xe5e308
class IBotController {
public:
    virtual ~IBotController();
    virtual void Unk_1(); virtual void Unk_2(); virtual void Unk_3(); virtual void Unk_4();
    virtual void Unk_5(); virtual void Unk_6(); virtual void Unk_7(); virtual void Unk_8();
    virtual void Unk_9(); virtual void Unk_10(); virtual void Unk_11();
};

// src: schema CPlayerInfo (sizeof 0x18)
class CPlayerInfo : public IBotController, public IPlayerInfo {
public:
    Vector GetAbsOrigin() override;
    QAngle GetAbsAngles() override;
    const char* GetModelName() override; // src: server.dll:0x8f40f0

    CBasePlayer* m_pParent; // src: schema m_pParent +0x10
};
static_assert(offsetof(CPlayerInfo, m_pParent) == 0x10, "CPlayerInfo::m_pParent");
static_assert(sizeof(CPlayerInfo) == 0x18, "CPlayerInfo size");
