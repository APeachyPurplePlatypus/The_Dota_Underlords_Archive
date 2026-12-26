// src: client.dll 0xc6fe90..0xc8790b: atexit destructors (`.text$yd`, 123 B each) of file-scope
//      CUtlVector<T> objects: ~CUtlVector (RemoveAll, CUtlMemory::Purge) followed by ~CUtlMemory (Purge again),
//      public tier1/utlvector.h + utlmemory.h. One definition per shipped global; the compiler emits one
//      `??__F<name>@@YAXXZ` per object.
// The objects belong to many different translation units; they are gathered here per module until those units
// are reconstructed. Names marked `guess:` are descriptive guesses from the code that reads the object; names
// marked `src:` are the ones recorded sources already use for the same address. Element types are known only
// where a class is named; the destructor code is the same for every trivially destructible element type, so
// the others are declared with `void*` elements (guess).
// Canonical recipe: area=game (14.29, --profile valve, /Ob3 /fp:fast); also identical on 14.29.30037.

#include "../../include/source2/tier1/utlvector.h"

class IGameSystemHost;
// guess: 16-byte game-system slot, declared as in work/include/source2/host_systems.h (that header cannot be
//        included next to tier1/utlmemory.h: its tier0 logging declarations clash)
struct GameSystemSlot_t {
    IGameSystemHost* m_pSystem; // +0x00
    uint64_t m_nFlags;          // +0x08
};

class CEnvTimeOfDayPreviewer;
class C_PrecipitationBlocker;
class C_Team;
class IGameSystem;

// src: client.dll:0xc6fe90 (123 B), object at client.dll:0x11315f0
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector1;

// src: client.dll:0xc6ff20 (123 B), object at client.dll:0x1143c68
// guess: readers carry str "CPanoramaWorldPanel::Init" / "panorama_world_panel_%d"
static CUtlVector<void*> s_PanoramaWorldPanels;

// src: client.dll:0xc70470 (123 B), object at client.dll:0x10a8288
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector2;

// src: client.dll:0xc70560 (123 B), object at client.dll:0x1143ef8
// guess: read by C_PointClientUIWorldPanel methods
static CUtlVector<void*> s_PointClientUIWorldPanels;

// src: client.dll:0xc70cc0 (123 B), object at client.dll:0x1190ed0
// guess: only reader FUN_0b6470 sits among the heropedia panel code
static CUtlVector<void*> s_HeropediaVector;

// src: client.dll:0xc71c20 (123 B), object at client.dll:0x1147928
// guess: readers carry str "RewardPopupQueueNotEmpty"
static CUtlVector<void*> s_RewardPopupQueue;

// src: client.dll:0xc71cf0 (123 B), object at client.dll:0x1147c08
// guess: readers carry str "SupportGrantPopup" (CDAC_UI_Popup_Support_Grant, FUN_1d4270 appends)
static CUtlVector<void*> s_SupportGrantPopupQueue;

// src: client.dll:0xc72050 (123 B), object at client.dll:0x1148598
// guess: readers carry str "SellUnitBinder" / "ShopToggleBinder" / "Buy1Binder"
static CUtlVector<void*> s_KeyBinders;

// src: client.dll:0xc72430 (123 B), object at client.dll:0x11490a8
// guess: read by CInfoDynamicShadowHint::Spawn
static CUtlVector<void*> s_InfoDynamicShadowHints;

// src: client.dll:0xc72840 (123 B), object at client.dll:0x1196188
// guess: readers carry str "BuildCubemaps" / "WorldRenderer/EnvironmentMapFaceSize"
static CUtlVector<void*> s_CubemapBuildVector;

// src: client.dll:0xc72b70 (123 B), object at client.dll:0x114a428
// src: name from work/include/source2/server_engine_dac_concommands.h (server twin)
CUtlVector<CEnvTimeOfDayPreviewer*> g_TimeOfDayPreviewers;

// src: client.dll:0xc72de0 (123 B), object at client.dll:0x10aac78
// src: same object as host.dll:0x39a730 (dynamic initializer client.dll:0x025aa0)
CUtlVector<GameSystemSlot_t> g_vecHostSystems(0, 4);

// src: client.dll:0xc72e60 (123 B), object at client.dll:0x10aac48
// src: same object as host.dll:0x39a718 (dynamic initializer client.dll:0x025ae0)
CUtlVector<void*> g_vecActiveHostSystems(0, 4);

// src: client.dll:0xc72fa0 (123 B), object at client.dll:0x114bb28
// guess: a reader carries str "%s:  IGameSystem::LoopInitAllSystems(finish)" (as the server twin)
static CUtlVector<void*> s_GameSystemsSecondary;

// src: client.dll:0xc730b0 (123 B), object at client.dll:0x114ba88
// guess: str "IGameSystem::InitAllSystems" (game/gamecore/igamesystem.cpp); public SDK name
static CUtlVector<IGameSystem*> s_GameSystems;

// src: client.dll:0xc73260 (123 B), object at client.dll:0x114c6d8
// guess: readers carry str "-loose" / "-multiple" / "-toggle" and "Client Physics"
static CUtlVector<void*> s_PhysicsDebugCommandVector;

// src: client.dll:0xc737e0 (123 B), object at client.dll:0x114c898
// guess: readers carry str "CPhysicsGameSystem::PullKinematicTransformsWorker"
static CUtlVector<void*> s_PhysicsGameSystemVector;

// src: client.dll:0xc73880 (123 B), object at client.dll:0x114ca18
// guess: two readers (FUN_2c17f0, FUN_2c1a6a), twins of the server pair before CRenderGameSystem
static CUtlVector<void*> s_RenderGameSystemVector;

// src: client.dll:0xc74a50 (123 B), object at client.dll:0x114e678
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector3;

// src: client.dll:0xc750c0 (123 B), object at client.dll:0x1151c68
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector4;

// src: client.dll:0xc75190 (123 B), object at client.dll:0x1151da8
// guess: read by C_GlobalLight methods
static CUtlVector<void*> s_GlobalLights;

// src: client.dll:0xc75300 (123 B), object at client.dll:0x1197928
// guess: readers FUN_5d6f70..FUN_5d7396 follow the CGlobalLightBase tool-object factory
static CUtlVector<void*> s_GlobalLightBaseVector;

// src: client.dll:0xc75800 (123 B), object at client.dll:0x1151ef8
// guess: read by the C_BodyComponentBaseAnimating m_animationController network-var code
static CUtlVector<void*> s_AnimationControllerVector;

// src: client.dll:0xc78930 (123 B), object at client.dll:0x10b2e10
// guess: readers FUN_6769cb / FUN_676d1c just before the DAC client console commands
static CUtlVector<void*> s_DACClientCommandVector;

// src: client.dll:0xc78cc0 (123 B), object at client.dll:0x1154318
// guess: readers FUN_718fd0 / FUN_71a677 among the CGameSceneNode update functions
static CUtlVector<void*> s_SceneNodeVectorA;

// src: client.dll:0xc78d40 (123 B), object at client.dll:0x11543b8
// guess: readers FUN_718fd0 / FUN_71abd8 among the CGameSceneNode update functions
static CUtlVector<void*> s_SceneNodeVectorB;

// src: client.dll:0xc78dc0 (123 B), object at client.dll:0x11544e8
// guess: readers carry the path str game/client/c_baseentity.cpp
static CUtlVector<void*> s_BaseEntityVector;

// src: client.dll:0xc7c9c0 (123 B), object at client.dll:0x11582a8
// guess: read by C_DOTA_LightInfo methods
static CUtlVector<void*> s_DOTALightInfos;

// src: client.dll:0xc7d790 (123 B), object at client.dll:0x115abd8
// src: name from work/include/source2/client_team.h; public SDK c_team.cpp `CUtlVector<C_Team*> g_Teams;`
CUtlVector<C_Team*> g_Teams;

// src: client.dll:0xc7de30 (123 B), object at client.dll:0x10b9cd0
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector5;

// src: client.dll:0xc7f3f0 (123 B), object at client.dll:0x115c208
// guess: read by C_ColorCorrection methods
static CUtlVector<void*> s_ColorCorrections;

// src: client.dll:0xc7f470 (123 B), object at client.dll:0x115c2b8
// src: name from work/include/source2/client_color_correction_volume.h
CUtlVector<void*> g_ColorCorrVolumes;

// src: client.dll:0xc808d0 (123 B), object at client.dll:0x115d248
// guess: readers carry str "center" / "top" / "topleft" / "topright"
static CUtlVector<void*> s_ScreenAnchorNameVector;

// src: client.dll:0xc80970 (123 B), object at client.dll:0x115d2e8
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector6;

// src: client.dll:0xc80cc0 (123 B), object at client.dll:0x115d4d8
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector7;

// src: client.dll:0xc81580 (123 B), object at client.dll:0x115dc38
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector8;

// src: client.dll:0xc81600 (123 B), object at client.dll:0x115dd68
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector9;

// src: client.dll:0xc81e60 (123 B), object at client.dll:0x1179518
// guess: readers in CImpactEffectsManager::Init's neighbourhood and the temp-entity dispatchers
static CUtlVector<void*> s_ImpactEffectsVector;

// src: client.dll:0xc82360 (123 B), object at client.dll:0x119ec68
// guess: readers carry str "vr_disable_view_override"
static CUtlVector<void*> s_ViewOverrideVector;

// src: client.dll:0xc82f80 (123 B), object at client.dll:0x115fa08
// guess: readers follow CClient_Precipitation::OnDataChanged
static CUtlVector<void*> s_Precipitations;

// src: client.dll:0xc83030 (123 B), object at client.dll:0x115faa8
// guess: readers carry str "particles/rain_fx/ash_outer.vpcf" and siblings
static CUtlVector<void*> s_PrecipitationParticleVector;

// src: client.dll:0xc830b0 (123 B), object at client.dll:0x115fb48
// src: name from work/include/source2/client_precipitation_blocker.h
CUtlVector<C_PrecipitationBlocker*> g_PrecipitationBlockers;

// src: client.dll:0xc85b50 (123 B), object at client.dll:0x1160d98
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector10;

// src: client.dll:0xc85dd0 (123 B), object at client.dll:0x1160e38
// src: name from work/include/source2/dac_item_system_g12.h (CDACItemSystem::RegisterListener twin rows)
CUtlVector<void*> g_vecDACItemSystemListeners;

// src: client.dll:0xc86240 (123 B), object at client.dll:0x11612c8
// guess: 204 readers; the string-carrying ones load popup layouts ("file://{resources}/layout/popups/popup_claim_...")
static CUtlVector<void*> s_PendingPopupRequests;

// src: client.dll:0xc867d0 (123 B), object at client.dll:0x11178e8
// src: name from work/src/client.dll/0xa34420_CLabelledDebugHelper.cpp
CUtlVector<void*> g_vecDebugScopes;

// src: client.dll:0xc86980 (123 B), object at client.dll:0x111b118
// guess: only reader FUN_a558d3 in the entity system range
static CUtlVector<void*> s_EntitySystemVectorA;

// src: client.dll:0xc86a00 (123 B), object at client.dll:0x111b100
// guess: readers carry str "target input not found" (entity2/entitysystem.cpp)
static CUtlVector<void*> s_EntitySystemVectorB;

// src: client.dll:0xc86be0 (123 B), object at client.dll:0x111b8a0
// guess: read by GCSDK::FindMsgHandlerById
static CUtlVector<void*> s_GCMsgHandlers;

// src: client.dll:0xc86e70 (123 B), object at client.dll:0x11214e0
// guess: readers FUN_aef7e6 / FUN_aefb8a, twins of the server navlib pair
static CUtlVector<void*> s_NavlibVector;

// src: client.dll:0xc86f10 (123 B), object at client.dll:0x11216a0
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector11;

// src: client.dll:0xc87090 (123 B), object at client.dll:0x1124240
// guess: readers FUN_bade90..FUN_bae003 after panorama::CStylePropertyFactory's constructor
static CUtlVector<void*> s_StylePropertyFactoryVectorA;

// src: client.dll:0xc87110 (123 B), object at client.dll:0x1124208
// guess: readers FUN_bae020..FUN_bae193 after panorama::CStylePropertyFactory's constructor
static CUtlVector<void*> s_StylePropertyFactoryVectorB;

// src: client.dll:0xc87190 (123 B), object at client.dll:0x1124220
// guess: sits between the two style-property factory vectors (+0x18 / -0x20); no code reference besides this destructor
static CUtlVector<void*> s_StylePropertyFactoryVectorC;

// src: client.dll:0xc87890 (123 B), object at client.dll:0x112d9e0
// guess: reader carries str "const unsigned int __cdecl Reflection::Object..."
static CUtlVector<void*> s_ReflectionObjectVector;
