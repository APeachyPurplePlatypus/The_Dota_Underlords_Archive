// src: RTTI .?AVCFuncAreaPortalWindow@@, .?AVCFogTrigger@@, .?AVCTriggerSndSosOpvar@@, .?AVCSoundEventParameter@@,
//      .?AVCFuncElectrifiedVolume@@, .?AVCFuncCombineBarrier@@, .?AVCTriggerLook@@; schema class bindings of the same
//      names (ops function at binding +0x68: work/cal/so1/symmap_server.dll.json).
// Schema class ops (ops 2..6) of seven entity classes whose constructors are inline:
//   server.dll:0x43c030 (202 B) CFuncAreaPortalWindow   0x3cc1a0 (186 B) CFogTrigger
//   server.dll:0x449a00 (216 B) CTriggerSndSosOpvar     0x95cf40 (204 B) CSoundEventParameter
//   server.dll:0x896ba0 (236 B) CFuncElectrifiedVolume  0x896960 (252 B) CFuncCombineBarrier
//   server.dll:0x9873e0 (292 B) CTriggerLook
#include "source2/server_entities.h"
#include "source2/server_func_areaportal_window.h"
#include "source2/server_fog_trigger.h"
#include "source2/server_trigger_snd_sos_opvar.h"
#include "source2/server_sound_event_parameter.h"
#include "source2/server_func_electrified_volume.h"
#include "source2/server_func_brush.h"
#include "source2/server_trigger_look.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CFuncAreaPortalWindow>(int, void*, const void*);
template void* SchemaVirtualClassOps<CFogTrigger>(int, void*, const void*);
template void* SchemaVirtualClassOps<CTriggerSndSosOpvar>(int, void*, const void*);
template void* SchemaVirtualClassOps<CSoundEventParameter>(int, void*, const void*);
template void* SchemaVirtualClassOps<CFuncElectrifiedVolume>(int, void*, const void*);
template void* SchemaVirtualClassOps<CFuncCombineBarrier>(int, void*, const void*);
template void* SchemaVirtualClassOps<CTriggerLook>(int, void*, const void*);
