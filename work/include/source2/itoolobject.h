#pragma once
// src: RTTI .?AVIToolObject@@ (vtables client.dll:0xd08d00 / server.dll, 11 slots); str "const unsigned int __cdecl
//      IToolObject::MyTypeID(void)"; mac552 "static const ::Reflection::TypeID IToolObject::MyTypeID()".
// The interface of objects the tools can create and edit (lights, cubemaps, light probe volumes, the time-of-day
// previewer). Slot map from the vtables of IToolObject, CBaseCubemap, CBaseLightProbeVolume, CEnvTimeOfDayPreviewer,
// CGlobalLightBase and CLightInfoBase (work/cal/xp2/rtti_win_client.json): the destructor is slot 3 (the schema class
// ops of CLightInfoBase delete through `call [vtable+0x18]`, client.dll:0x990450).
// guess: every method name except MyTypeID (no name of this interface survives in any build); see guessed-names.md.
#include <stdint.h>

class CEntityKeyValues;

class IToolObject {
public:
    // The reflection type id of this interface: a static initialised once from the hash of the function signature.
    static const unsigned int MyTypeID();

    virtual unsigned int GetTypeID() const;                  // slot 0 (+0x00) client.dll:0x074490: returns MyTypeID()
    // slots 1 / 2 (+0x08 / +0x10): one body, client.dll:0x074570: `nTypeID == MyTypeID() ? this : nullptr`
    virtual const IToolObject* CastTo(unsigned int nTypeID) const;
    virtual IToolObject* CastTo(unsigned int nTypeID);
    virtual ~IToolObject();                                  // slot 3 (+0x18)
    // slot 4 (+0x20): empty in the interface. CLightInfoBase (client.dll:0x982d20), CGlobalLightBase (0x5d2280) and
    // CBaseCubemap (0x268ab0) read their settings from the object passed in, by key hash (first key of CLightInfoBase:
    // "inner_radius"); CEnvTimeOfDayPreviewer (0x27d920) rebuilds its state.
    virtual void ReadKeyValues(const CEntityKeyValues* pKeyValues);
    // slot 5 (+0x28): empty in the interface; CGlobalLightBase (client.dll:0x5d4e60) copies key values into members.
    virtual void UpdateFromKeyValues(const CEntityKeyValues* pKeyValues);
    // slot 6 (+0x30): returns null in the interface; CBaseCubemap (client.dll:0x269600) and CBaseLightProbeVolume
    // (0x273fc0) create their scene object here.
    virtual void* CreateSceneObject(void* pDesc, void* pWorld);
    virtual bool Unk_07(void* pOut);  // slot 7 (+0x38): false in the interface; only CEnvTimeOfDayPreviewer overrides it (client.dll:0x27d940)
    virtual void* Unk_08(void* pArg); // slot 8 (+0x40): null in the interface; only CEnvTimeOfDayPreviewer overrides it (client.dll:0x27d960)
    virtual void* Unk_09(void* pArg); // slot 9 (+0x48): null in the interface; only CEnvTimeOfDayPreviewer overrides it (client.dll:0x27d9a0)
    virtual bool Unk_10();            // slot 10 (+0x50): false in the interface; no override in either module
};
static_assert(sizeof(IToolObject) == 0x08, "IToolObject size");
