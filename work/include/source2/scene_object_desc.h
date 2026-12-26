#pragma once
// src: RTTI .?AVISceneObjectDesc@@ and .?AV?$ISceneObjectDescBase@VCGlowHelperSceneObject@@@@; 15 slots, read in the vtables
//      client.dll:0xe826a0 (glow helper), 0xe1aac0 (deferred light), 0xd08168 (world panel).
// THE single definition of the scene object description for the client.
// The slots without a name are named by their number only. guess: the names that carry no source

#include "scene_object.h"
#include "tier0_memalloc.h"

class ISceneObjectDesc {
public:
    virtual const char* GetName() const { return ""; }  // slot 0: every class returns its own class name, e.g. client.dll:0x5c5670 "CDeferredLightObjectDesc"
    virtual void DescSlot1() {}
    virtual void DescSlot2() {}
    virtual void DescSlot3() {}
    virtual void DescSlot4() {}
    virtual void DestroyObject(CSceneObject* pObject) { delete pObject; } // slot 5 (+0x28): client.dll:0x0869c0
    virtual void DescSlot6() {}
    virtual void DescSlot7() {}
    virtual void DescSlot8() {}
    virtual void DescSlot9() {}
    virtual void DescSlot10() {}
    virtual void DescSlot11() {}                        // slot 11 (+0x58): bounds of the object, client.dll:0x079ca0
    virtual void DescSlot12() {}
    virtual void DescSlot13() {}
    virtual CSceneObject* CreateObject() { return nullptr; } // slot 14 (+0x70): client.dll:0x8250d0, 0x5c5680, 0x078910
};

template <typename T>
class ISceneObjectDescBase : public ISceneObjectDesc {
public:
    CSceneObject* CreateObject() override { return new T(); }
};
