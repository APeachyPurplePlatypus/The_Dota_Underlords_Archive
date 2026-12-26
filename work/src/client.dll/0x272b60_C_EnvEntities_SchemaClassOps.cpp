// src: RTTI .?AVC_EnvCubemapFog@@, .?AVC_EnvSky@@, .?AVC_TonemapController2Alias_env_tonemap_controller2@@, .?AVC_TonemapController2@@, .?AVC_EnvVolumetricFogVolume@@, .?AVC_ColorCorrection@@, .?AVC_PostProcessController@@, .?AVC_TintController@@, .?AVC_ColorCorrectionVolume@@, .?AVC_DynamicLight@@, .?AVC_EnvDOFController@@, .?AVC_Func_LOD@@, .?AVC_ShadowControl@@;
//      schema class bindings of the same names (ops function stored at binding +0x68: work/cal/so1/symmap_client.dll.json).
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, binding) of environment / controller entity classes (networked members are zeroed by their own constructors before the constructor body runs).
// The inline constructor of each class is what the function is made of: see the class headers.
//   client.dll:0x272b60 (245 B) C_EnvCubemapFog
//   client.dll:0x277a90 (305 B) C_EnvSky
//   client.dll:0x27ee40 (273 B) C_TonemapController2Alias_env_tonemap_controller2
//   client.dll:0x27ef70 (273 B) C_TonemapController2
//   client.dll:0x289db0 (249 B) C_EnvVolumetricFogVolume
//   client.dll:0x2ff710 (296 B) C_ColorCorrection
//   client.dll:0x306d40 (292 B) C_PostProcessController
//   client.dll:0x308920 (217 B) C_TintController
//   client.dll:0x7efd40 (233 B) C_ColorCorrectionVolume
//   client.dll:0x7f1c40 (240 B) C_DynamicLight
//   client.dll:0x7f4740 (254 B) C_EnvDOFController
//   client.dll:0x7f8690 (217 B) C_Func_LOD
//   client.dll:0x807ad0 (271 B) C_ShadowControl
#include "source2/client_env_cubemap_fog.h"
#include "source2/client_env_sky.h"
#include "source2/client_tonemap_controller2.h"
#include "source2/client_env_volumetric_fog_volume.h"
#include "source2/client_color_correction.h"
#include "source2/client_color_correction_volume.h"
#include "source2/client_post_process_controller.h"
#include "source2/client_tint_controller.h"
#include "source2/client_env_dof_controller.h"
#include "source2/client_func_lod.h"
#include "source2/client_shadow_control.h"
#include "source2/client_dynamic_light.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<C_EnvCubemapFog>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvSky>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_TonemapController2Alias_env_tonemap_controller2>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_TonemapController2>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvVolumetricFogVolume>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_ColorCorrection>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_PostProcessController>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_TintController>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_ColorCorrectionVolume>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DynamicLight>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvDOFController>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_Func_LOD>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_ShadowControl>(int, void*, const void*);
