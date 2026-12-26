// src: RTTI .?AVCDACParty@@; string "Create(CDACParty)", with which 0x642fb0 registers the function; public SDK
//      gcsdk/sharedobject.h (REG_SHARED_OBJECT_SUBCLASS, CreateSharedObjectSubclass).
#include "source2/tier0_memalloc.h"
#include "source2/client_dac_party.h"

template <class SharedObjectSubclass_t>
GCSDK::CSharedObject* CreateSharedObjectSubclass() {
    return new SharedObjectSubclass_t;
}

// client.dll:0x662c00
template GCSDK::CSharedObject* CreateSharedObjectSubclass<CDACParty>();
