// Atexit destructors of global strong resource handles of client.dll whose defining source file is not reconstructed yet.
// Each global is one CStrongHandle<T> (work/include/source2/resource_strong_handle.h); the compiler emits a 128-byte
// `dynamic atexit destructor` per global in .text$yd. Only globals that game code reads are listed here, named from that
// code; every name is a guess, and so is every resource type tag (the tag does not change the destructor).
// Recipe: game area translation units, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast. The destructors themselves sit in
// the linker's .text$yd block above the positional game range (client.dll >= 0xa44650).
#include "../../include/source2/resource_strong_handle.h"

// src: str "envMapArray.vtex" (the code at client.dll 0x267e20..0x267f2c creates a texture under that name and stores it
//      here; FUN_267a30 reads the handle under a mutex whose lock call carries the __FILE__ string of
//      game/shared/env_cubemap.cpp). Destructor client.dll 0xc726b0.
CStrongHandle<InfoForResourceTypeCTextureBase> g_hEnvMapArray; // src: client.dll:0x1149a88 (name guess)

// src: str "LightProbeVolumeDebugColors" (the code at client.dll 0x274e69..0x274f61 creates a texture under that name and
//      stores it here);
//      RTTI CBaseLightProbeVolume: its destructor FUN_273320 releases the handle when the last volume goes away.
//      Destructor client.dll 0xc72a40.
CStrongHandle<InfoForResourceTypeCTextureBase> g_hLightProbeVolumeDebugColors; // src: client.dll:0x1149f68 (name guess)

// src: FUN_7c0fd0, the C_BaseCombatCharacter function that switches schema field m_nWaterWakeMode (+0xb24): modes 3 and 2
//      pick the first two handles for the new wake effect, mode 1 uses the third. No code writes them.
//      Destructors client.dll 0xc7c5b0, 0xc7c630, 0xc7c6b0.
// guess: particle system definitions (the mode 1 handle is copied into a CEffectData, RTTI vtable client.dll:0xd5fa58),
//        named after the mode.
CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> g_hWaterWakeMode3Effect; // src: client.dll:0x11576d8 (name guess)
CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> g_hWaterWakeMode2Effect; // src: client.dll:0x1157e88 (name guess)
CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> g_hWaterWakeMode1Effect; // src: client.dll:0x1157f18 (name guess)

// src: str "materials/cable/rope_shadowdepth.vmat" (FUN_801ca0 looks the material up by that name and stores it here).
//      Destructor client.dll 0xc7d4a0.
CStrongHandle<InfoForResourceTypeIMaterial2> g_hRopeShadowDepthMaterial; // src: client.dll:0x1159bc8 (name guess)

// src: RTTI CDecalGameSystem (FUN_83ee90 and FUN_8416d0 leave at once while the first handle is null; FUN_83dd20, slot 8
//      of the CDecalGameSystem vtable, hands the second to FUN_83f630, and the FUN_83ee90 chain at 0x83f335 / 0x83f37f
//      passes the second and third as the values set under tokens 0xc502b00d and 0xbd9f9882).
//      Destructors client.dll 0xc7f6a0, 0xc7f720, 0xc7f7a0.
// guess: one material and two textures set as attributes; the resource names are not in the reading code.
CStrongHandle<InfoForResourceTypeIMaterial2> g_hDecalSystemMaterial;              // src: client.dll:0x115c5e8 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hDecalSystemAttributeTexture1;   // src: client.dll:0x115c678 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hDecalSystemAttributeTexture2;   // src: client.dll:0x115c708 (name guess)
