#pragma once
// src: RTTI (.?AVISharedObjectListener@GCSDK@@ in client.dll & server.dll)
// Canonical shared GCSDK::ISharedObjectListener interface included by
// client_dac_gcsystem.h and server_gcsystem.h.

#include <stdint.h>

namespace GCSDK {

struct CSOID; // gcsdk_shared_object_cache.h
class CSharedObject; // econ_item.h

// Five slots (CDACServerGCSystem's sub-object vtable server.dll:0xde7260: slot 3 SOCacheSubscribed 0x31d6c0, slot 4
// SOCacheUnsubscribed 0x31d700). The client's dispatch loops call slot 0 on create, 1 on update, 2 on destroy (server.dll:0xb46300,
// 0xb46400, 0xb46380). The owner is a 16-byte id passed by value, that is by hidden reference.
class ISharedObjectListener {
public:
    virtual void SOCreated(CSOID owner, const CSharedObject* pObject, int32_t eEvent);
    virtual void SOUpdated(CSOID owner, const CSharedObject* pObject, int32_t eEvent);
    virtual void SODestroyed(CSOID owner, const CSharedObject* pObject, int32_t eEvent);
    virtual void SOCacheSubscribed(CSOID owner, int32_t eEvent);
    virtual void SOCacheUnsubscribed(CSOID owner, int32_t eEvent);
};

} // namespace GCSDK
