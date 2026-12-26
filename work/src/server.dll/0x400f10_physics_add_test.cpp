// src: str "physics_add_test" (dyninit server.dll:0x57920), "add test object"
// server.dll:0x400f10 (470 B): the console command creates a spherical test body in the main physics world
// and appends it to s_vecPhysicsTestObjects (cleared by physics_remove_test at server.dll:0x4010f0).
#include "source2/physics_game_system.h"
#include "source2/tier1/utlvector.h"

class CCommandContext;
class CCommand;

extern const Vector vec3_origin; // src: server.dll:0x12557a0
extern CUtlVector<void*> s_vecPhysicsTestObjects; // src: server.dll:0x1278c38, removed by physics_remove_test

// src: guess - vphysics2 body interface subset; slot 9 (+0x48) adds a sphere shape at origin with radius
class IPhysicsTestBody {
public:
    virtual void BodySlot0() = 0; virtual void BodySlot1() = 0; virtual void BodySlot2() = 0;
    virtual void BodySlot3() = 0; virtual void BodySlot4() = 0; virtual void BodySlot5() = 0;
    virtual void BodySlot6() = 0; virtual void BodySlot7() = 0; virtual void BodySlot8() = 0;
    virtual void AddSphereShape(const Vector& vecCenter, float flRadius) = 0; // slot 9 (+0x48)
};

// src: guess - vphysics2 world slot 91 (+0x2d8) creates a test body (paired with VFunc_92 at +0x2e0 in physics_game_system.h)
class IPhysicsTestWorld {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0;
    virtual IPhysicsTestBody* CreateTestBody() = 0; // slot 91 (+0x2d8)
};

// server.dll:0x400f10
void physics_add_test(const CCommandContext&, const CCommand&) {
    CPhysicsGameSystem::PhysicsWorld_t* pMainWorld = g_pPhysicsGameSystem->FindSpawnGroupWorld(CUtlStringToken{ 0 });
    if (!pMainWorld || !pMainWorld->m_pWorld)
        return;

    IPhysicsTestBody* pBody = reinterpret_cast<IPhysicsTestWorld*>(pMainWorld->m_pWorld)->CreateTestBody();
    pBody->AddSphereShape(vec3_origin, 10.0f);
    s_vecPhysicsTestObjects.AddToTail(pBody);
}
