// src: schema class operations of entities (138 B each, server.dll). Class: vtable stored by the constructor that ops 2 and 4 call,
//      and its size in the schema (server.dll.json) equals the allocation of op 2.
// Unproven references: 2 of 3 each (g_pMemAlloc is proven, the constructor twice is not), CLogicAuto none.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/point_camera_g13.h"
#include "source2/server_color_correction.h"
#include "source2/server_color_correction_volume.h"
#include "source2/server_debug_history.h"
#include "source2/server_devtest.h"
#include "source2/server_entities.h"
#include "source2/server_env_cubemap.h"
#include "source2/server_env_projected_texture.h"
#include "source2/server_env_sky.h"
#include "source2/server_env_volumetric_fog_controller.h"
#include "source2/server_func_areaportal_window.h"
#include "source2/server_info_data_g13.h"
#include "source2/server_logic_auto.h"
#include "source2/server_logic_npc_counter.h"
#include "source2/server_multi_source.h"
#include "source2/server_phys_box.h"
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/server_ragdoll_prop_attached.h"
#include "source2/server_rope_keyframe.h"
#include "source2/server_sound_opvar_obb.h"
#include "source2/server_sprite.h"
#include "source2/server_trigger.h"
#include "source2/server_viewmodel.h"
#include "source2/sky_camera_g13.h"

template void* SchemaVirtualClassOps<CEnvCubemap>(int, void*, const void*); // server.dll:0x3b49d0, constructor 0x3b4400
template void* SchemaVirtualClassOps<CEnvSky>(int, void*, const void*); // server.dll:0x3b8810, constructor 0x3b84a0
template void* SchemaVirtualClassOps<CEnvVolumetricFogController>(int, void*, const void*); // server.dll:0x3c92d0, constructor 0x3c83f0
template void* SchemaVirtualClassOps<CPointCamera>(int, void*, const void*); // server.dll:0x3d3100, constructor 0x3d1880
template void* SchemaVirtualClassOps<CBaseCombatWeapon>(int, void*, const void*); // server.dll:0x3dbda0, constructor 0x7c58c0
template void* SchemaVirtualClassOps<CBaseViewModel>(int, void*, const void*); // server.dll:0x3dbe30, constructor 0x7f0c50
template void* SchemaVirtualClassOps<CSprite>(int, void*, const void*); // server.dll:0x3e1160, constructor 0x966d10
template void* SchemaVirtualClassOps<CBreakableProp>(int, void*, const void*); // server.dll:0x4311a0, constructor 0x70be50
template void* SchemaVirtualClassOps<CColorCorrection>(int, void*, const void*); // server.dll:0x431230, constructor 0x807550
template void* SchemaVirtualClassOps<CDynamicProp>(int, void*, const void*); // server.dll:0x438580, constructor 0x7193b0
template void* SchemaVirtualClassOps<CEnvProjectedTexture>(int, void*, const void*); // server.dll:0x4396e0, constructor 0x825170
template void* SchemaVirtualClassOps<CFuncAreaPortalBase>(int, void*, const void*); // server.dll:0x43bfa0, constructor 0x83f690
template void* SchemaVirtualClassOps<CInfoData>(int, void*, const void*); // server.dll:0x43df80, constructor 0x43e010
template void* SchemaVirtualClassOps<CPhysBox>(int, void*, const void*); // server.dll:0x441fc0, constructor 0x442050
template void* SchemaVirtualClassOps<CPhysicsProp>(int, void*, const void*); // server.dll:0x445d60, constructor 0x924330
template void* SchemaVirtualClassOps<CRopeKeyframe>(int, void*, const void*); // server.dll:0x446420, constructor 0x930ff0
template void* SchemaVirtualClassOps<CSkyCamera>(int, void*, const void*); // server.dll:0x446b80, constructor 0x94c1d0
template void* SchemaVirtualClassOps<CBaseTrigger>(int, void*, const void*); // server.dll:0x4493c0, constructor 0x96f050
template void* SchemaVirtualClassOps<CColorCorrectionVolume>(int, void*, const void*); // server.dll:0x8094c0, constructor 0x808d70
template void* SchemaVirtualClassOps<CDebugHistory>(int, void*, const void*); // server.dll:0x81c340, constructor 0x81b720
template void* SchemaVirtualClassOps<CLogicNPCCounter>(int, void*, const void*); // server.dll:0x87cc00, constructor 0x87b6c0
template void* SchemaVirtualClassOps<CLogicAuto>(int, void*, const void*); // server.dll:0x87de20, constructor 0x87deb0
template void* SchemaVirtualClassOps<CMultiSource>(int, void*, const void*); // server.dll:0x889f00, constructor 0x889f90
template void* SchemaVirtualClassOps<CRagdollPropAttached>(int, void*, const void*); // server.dll:0x8c8d10, constructor 0x8c4380
template void* SchemaVirtualClassOps<CPropVRTrackedObject>(int, void*, const void*); // server.dll:0x921fc0, constructor 0x91f730
template void* SchemaVirtualClassOps<CSoundOpvarSetPointEntity>(int, void*, const void*); // server.dll:0x951880, constructor 0x94eb60
