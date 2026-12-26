// src: RTTI .?AVCLogicRelay@@, .?AVC_BaseVRHandAttachment@@, .?AVC_VRHandModelOverride@@ (client.dll); schema class
//      bindings of the same names (ops function stored at binding +0x68: work/cal/so1/symmap_client.dll.json).
// Schema class ops (ops 2..6) of three entity classes whose inline constructors build CEntityIOOutput members
// (vtable ??_7CEntityIOOutput@@6B@ + empty value):
//   client.dll:0x30f820 (244 B) CLogicRelay
//   client.dll:0x7a5070 (281 B) C_BaseVRHandAttachment
//   client.dll:0x8ae4d0 (281 B) C_VRHandModelOverride
// and the implicit scalar deleting destructor of CLogicRelay (client.dll:0x736b80, 189 B, vtable slot 1): the two outputs
// are destroyed without a vtable store, so the class declares no destructor of its own.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_logic_relay.h"
#include "source2/client_vr_hand_model_override.h"
#include "source2/schemasystem/schema_class_binding.h"

void __cdecl operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

template void* SchemaVirtualClassOps<CLogicRelay>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_BaseVRHandAttachment>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_VRHandModelOverride>(int, void*, const void*);
