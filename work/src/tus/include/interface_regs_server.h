#pragma once
// The interface registration table of server.dll, complete and in shipped order (135 entries, .rdata 0xc72d60).
// src: public hl2sdk interfaces/interfaces.cpp, g_pInterfaceGlobals; the strings and the order are the ones of the shipped table.
//      It is read by ReconnectInterfaces (server.dll:0xb5a560). The table's name is a guess (tier1_appinterfaces.h).
// Check against the shipped module: python work/scripts/check_interface_regs.py
// Purpose: a link-time build must know that the addresses of these globals are taken. The same table serves every group.
// Origin of a global's name: "dota" / "csgo" = that branch of the public hl2sdk; "ours" = our own header; "guess" = neither.
#include "source2/tier1/tier1_appinterfaces.h"

class IApplication;
class ICvar;
class IStringTokenSystem;
class IEventSystem;
class ITestScriptSystem;
class IProcessUtils;
class IPhysics2;
class IPhysics2ResourceManager;
class IBaseFileSystem;
class IFileSystem;
class IAsyncFileSystem;
class IResourceSystem;
class IResourceManifestRegistry;
class IResourceHandleUtils;
class ISchemaSystem;
class IResourceCompilerSystem;
class IMaterialSystem2;
class IPostProcessingSystem;
class IInputSystem;
class IInputStackSystem;
class IRenderDeviceMgr;
class IRenderUtils;
class ISoundSystem;
class ISoundOpSystemEdit;
class ISoundOpSystem;
class ISteamAudio;
class IDebugTextureInfo;
class IVBAllocTracker;
class IColorCorrectionSystem;
class IP4;
class IMdlLib;
class IQueuedLoader;
namespace vgui { class IVGui; }
namespace vgui { class IInput; }
namespace vgui { class IPanel; }
namespace vgui { class ISurface; }
namespace vgui { class ISchemeManager; }
namespace vgui { class ISystem; }
class ILocalize;
class IMediaFoundation;
class IAvi;
class IBik;
class IQuickTime;
class IMeshSystem;
class IMeshUtils;
class IRenderDevice;
class IRenderDeviceSetup;
class IRenderHardwareConfig;
class ISceneSystem;
class ISceneUtils;
class IWorldRendererMgr;
class IVGuiRenderSurface;
class IAssetSystem;
class IAssetSystemTest;
class IParticleSystemMgr;
class IScriptManager;
class IToolScriptManager;
class IPropertyEditorSystem;
class IMatchFramework;
class IPanoramaUIEngine;
class IPanoramaUIClient;
namespace panorama { class IUITextServices; }
class IToolFramework2;
class IMapBuilderMgr;
class IDotaCardGameClient;
class IHelpSystem;
class IToolSceneNodeFactory;
class IEconItemToolModel;
class IToolGameSimulationSystem;
class IToolGameSimulationDispatcher;
class ISchemaTestExternal_Two;
class ISchemaTestExternal_One;
class IAnimationSystem;
class IAnimationSystemUtils;
class IHammerMapLoader;
class IMaterialSystem2Utils;
class IFontManager;
class ITextLayout;
class IAssetPreviewSystem;
class IAssetBrowserSystem;
class IVConComm;
class IConfigurationSystem;
class IModelProcessingServices;
class INetworkSystem;
class INetworkSystemUtils;
class INetworkMessages;
class IFlattenedSerializers;
class ISerializedEntities;
class ISource2Client;
class IClientUI;
class IPrediction2;
class ISource2Server;
class ISource2ServerSerializers;
class ISource2Host;
class ISource2GameClients;
class ISource2GameEntities;
class IEngineServiceMgr;
class IHostStateMgr;
class INetworkService;
class INetworkClientService;
class INetworkP2PService;
class INetworkServerService;
class ITextMessageMgr;
class IToolService;
class IRenderService;
class IStatsService;
class IUserInfoChangeService;
class IVProfService;
class IInputService;
class IMapListService;
class IGameUIService;
class ISoundService;
class IBenchmarkService;
class IVDebugService;
class IKeyValueCache;
class IGameResourceService;
class IVEngineClient2;
class IVEngineServer2;
class INetworkStringTableContainer;
class IVPhysics2;
class IVPhysics2Handles;
class IUploadGameStats;
class IVREngineServer;
class IWorkshopSetup;
class IModelDocUtils;
class IAnimGraphEditorUtils;
class IModelProcessingScriptInterface;
class IExportSystem;
class INavSystem;

extern IApplication* g_pApplication;                                           // src: server.dll:0x1254240 dota
extern ICvar* g_pCVar;                                                         // src: server.dll:0x1254248 dota
extern IStringTokenSystem* g_pStringTokenSystem;                               // src: server.dll:0x1254250 ours
extern IEventSystem* g_pEventSystem;                                           // src: server.dll:0x12542c0 csgo
extern ITestScriptSystem* g_pTestScriptSystem;                                 // src: server.dll:0x12542c8 ours
extern IProcessUtils* g_pProcessUtils;                                         // src: server.dll:0x1254258 dota
extern IPhysics2* g_pPhysics2Old;                                              // src: server.dll:0x1254260 guess
extern IPhysics2ResourceManager* g_pPhysics2ResourceManager;                   // src: server.dll:0x12542b8 csgo
extern IBaseFileSystem* g_pBaseFileSystem;                                     // src: server.dll:0x1254328 guess
extern IFileSystem* g_pFullFileSystem;                                         // src: server.dll:0x1254320 dota
extern IAsyncFileSystem* g_pAsyncFileSystem;                                   // src: server.dll:0x1254330 dota
extern IResourceSystem* g_pResourceSystem;                                     // src: server.dll:0x1254360 dota
extern IResourceManifestRegistry* g_pResourceManifestRegistry;                 // src: server.dll:0x1254370 dota
extern IResourceHandleUtils* g_pResourceHandleUtils;                           // src: server.dll:0x1254368 dota
extern ISchemaSystem* g_pSchemaSystem;                                         // src: server.dll:0x1254350 dota
extern IResourceCompilerSystem* g_pResourceCompilerSystem;                     // src: server.dll:0x1254358 dota
extern IMaterialSystem2* g_pMaterialSystem2;                                   // src: server.dll:0x1254378 dota
extern IPostProcessingSystem* g_pPostProcessingSystem;                         // src: server.dll:0x1254380 dota
extern IInputSystem* g_pInputSystem;                                           // src: server.dll:0x1254388 dota
extern IInputStackSystem* g_pInputStackSystem;                                 // src: server.dll:0x1254390 dota
extern IRenderDeviceMgr* g_pRenderDeviceMgr;                                   // src: server.dll:0x1254318 dota
extern IRenderUtils* g_pRenderUtils;                                           // src: server.dll:0x1254428 dota
extern ISoundSystem* g_pSoundSystem;                                           // src: server.dll:0x1254430 dota
extern ISoundOpSystemEdit* g_pSoundOpSystemEdit;                               // src: server.dll:0x1254438 dota
extern ISoundOpSystem* g_pSoundOpSystem;                                       // src: server.dll:0x1254440 dota
extern ISteamAudio* g_pSteamAudio;                                             // src: server.dll:0x1254448 dota
extern IDebugTextureInfo* g_pMaterialSystemDebugTextureInfo;                   // src: server.dll:0x1254398 csgo
extern IVBAllocTracker* g_VBAllocTracker;                                      // src: server.dll:0x12543a0 csgo
extern IColorCorrectionSystem* colorcorrection;                                // src: server.dll:0x12543a8 csgo
extern IP4* g_pP4;                                                             // src: server.dll:0x12543b0 dota
extern IMdlLib* mdllib;                                                        // src: server.dll:0x12543b8 csgo
extern IQueuedLoader* g_pQueuedLoader;                                         // src: server.dll:0x12543c0 csgo
extern vgui::IVGui* g_pVGui;                                                   // src: server.dll:0x1254498 csgo
extern vgui::IInput* g_pVGuiInput;                                             // src: server.dll:0x1254490 csgo
extern vgui::IPanel* g_pVGuiPanel;                                             // src: server.dll:0x12544a0 csgo
extern vgui::ISurface* g_pVGuiSurface;                                         // src: server.dll:0x1254478 csgo
extern vgui::ISchemeManager* g_pVGuiSchemeManager;                             // src: server.dll:0x12544a8 csgo
extern vgui::ISystem* g_pVGuiSystem;                                           // src: server.dll:0x12544b0 csgo
extern ILocalize* g_pLocalize;                                                 // src: server.dll:0x12542e8 dota
extern IMediaFoundation* g_pMediaFoundation;                                   // src: server.dll:0x12544b8 dota
extern IAvi* g_pAVI;                                                           // src: server.dll:0x12544c0 dota
extern IBik* g_pBIK;                                                           // src: server.dll:0x12544c8 dota
extern IQuickTime* g_pQuickTime;                                               // src: server.dll:0x12544d0 guess
extern IMeshSystem* g_pMeshSystem;                                             // src: server.dll:0x1254450 dota
extern IMeshUtils* g_pMeshUtils;                                               // src: server.dll:0x1254458 dota
extern IRenderDevice* g_pRenderDevice;                                         // src: server.dll:0x1254410 dota
extern IRenderDeviceSetup* g_pRenderDeviceSetup;                               // src: server.dll:0x1254418 dota
extern IRenderHardwareConfig* g_pRenderHardwareConfig;                         // src: server.dll:0x1254420 dota
extern ISceneSystem* g_pSceneSystem;                                           // src: server.dll:0x1254468 dota
extern ISceneUtils* g_pSceneUtils;                                             // src: server.dll:0x1254470 dota
extern IWorldRendererMgr* g_pWorldRendererMgr;                                 // src: server.dll:0x12544d8 dota
extern IVGuiRenderSurface* g_pVGuiRenderSurface;                               // src: server.dll:0x1254460 csgo
extern IAssetSystem* g_pAssetSystem;                                           // src: server.dll:0x1254338 dota
extern IAssetSystemTest* g_pAssetSystemTest;                                   // src: server.dll:0x1254340 dota
extern IParticleSystemMgr* g_pParticleSystemMgr;                               // src: server.dll:0x1254508 dota
extern IScriptManager* g_pScriptManager;                                       // src: server.dll:0x1254480 dota
extern IToolScriptManager* g_pToolScriptManager;                               // src: server.dll:0x1254488 guess
extern IPropertyEditorSystem* g_pPropertyEditorSystem;                         // src: server.dll:0x1254348 dota
extern IMatchFramework* g_pMatchFramework;                                     // src: server.dll:0x12543c8 dota
extern IPanoramaUIEngine* g_pPanoramaUIEngine;                                 // src: server.dll:0x12543d8 dota
extern IPanoramaUIClient* g_pPanoramaUIClient;                                 // src: server.dll:0x12543e0 dota
extern panorama::IUITextServices* g_IUITextServices;                           // src: server.dll:0x12543e8 dota
extern IToolFramework2* g_pToolFramework2;                                     // src: server.dll:0x1254510 dota
extern IMapBuilderMgr* g_pWorldRendererBuilderMgr;                             // src: server.dll:0x1254538 guess
extern IMapBuilderMgr* g_pPhysicsBuilderMgr;                                   // src: server.dll:0x1254530 dota
extern IMapBuilderMgr* g_pVisBuilderMgr;                                       // src: server.dll:0x1254528 dota
extern IMapBuilderMgr* g_pEnvironmentMapBuilderMgr;                            // src: server.dll:0x1254520 guess
extern IMapBuilderMgr* g_pBakedLODBuilderMgr;                                  // src: server.dll:0x1254540 dota
extern IDotaCardGameClient* g_pDotaCardGameClient;                             // src: server.dll:0x1254268 guess
extern IHelpSystem* g_pHelpSystem;                                             // src: server.dll:0x1254270 dota
extern IToolSceneNodeFactory* g_pToolSceneNodeFactory;                         // src: server.dll:0x1254278 dota
extern IEconItemToolModel* g_pEconItemToolModel;                               // src: server.dll:0x1254280 dota
extern IToolGameSimulationSystem* g_pToolGameSimulationSystem;                 // src: server.dll:0x1254288 guess
extern IToolGameSimulationDispatcher* g_pToolGameSimulationDispatcher;         // src: server.dll:0x1254290 guess
extern ISchemaTestExternal_Two* g_pSchemaTestExternal_Two;                     // src: server.dll:0x1254298 dota
extern ISchemaTestExternal_One* g_pSchemaTestExternal_One;                     // src: server.dll:0x12542a0 dota
extern IAnimationSystem* g_pAnimationSystem;                                   // src: server.dll:0x12542a8 dota
extern IAnimationSystemUtils* g_pAnimationSystemUtils;                         // src: server.dll:0x12542b0 dota
extern IHammerMapLoader* g_pHammerMapLoader;                                   // src: server.dll:0x1254518 dota
extern IMaterialSystem2Utils* g_pMaterialSystem2Utils;                         // src: server.dll:0x12542f0 dota
extern IFontManager* g_pFontManager;                                           // src: server.dll:0x12542f8 dota
extern ITextLayout* g_pTextLayout;                                             // src: server.dll:0x1254300 dota
extern IAssetPreviewSystem* g_pAssetPreviewSystem;                             // src: server.dll:0x1254308 dota
extern IAssetBrowserSystem* g_pAssetBrowserSystem;                             // src: server.dll:0x1254310 dota
extern IVConComm* g_pVConComm;                                                 // src: server.dll:0x12543d0 dota
extern IConfigurationSystem* g_pConfigurationSystem;                           // src: server.dll:0x12542d0 guess
extern IModelProcessingServices* g_pModelProcessingServices;                   // src: server.dll:0x12542d8 dota
extern INetworkSystem* g_pNetworkSystem;                                       // src: server.dll:0x12544e0 dota
extern INetworkSystemUtils* g_pNetworkSystemUtils;                             // src: server.dll:0x12544e8 guess
extern INetworkMessages* g_pNetworkMessages;                                   // src: server.dll:0x12544f0 dota
extern IFlattenedSerializers* g_pFlattenedSerializers;                         // src: server.dll:0x12544f8 dota
extern ISerializedEntities* g_pSerializedEntities;                             // src: server.dll:0x1254500 dota
extern ISource2Client* g_pSource2Client;                                       // src: server.dll:0x1254568 dota
extern IClientUI* g_pIClientUI;                                                // src: server.dll:0x1254570 dota
extern IPrediction2* g_pClientSidePrediction;                                  // src: server.dll:0x12545c8 dota
extern ISource2Server* g_pSource2Server;                                       // src: server.dll:0x1254580 dota
extern ISource2ServerSerializers* g_pSource2ServerSerializers;                 // src: server.dll:0x1254588 guess
extern ISource2Host* g_pSource2Host;                                           // src: server.dll:0x12545a0 dota
extern ISource2GameClients* g_pSource2GameClients;                             // src: server.dll:0x1254590 dota
extern ISource2GameEntities* g_pSource2GameEntities;                           // src: server.dll:0x1254598 dota
extern IEngineServiceMgr* g_pEngineServiceMgr;                                 // src: server.dll:0x12545d8 dota
extern IHostStateMgr* g_pHostStateMgr;                                         // src: server.dll:0x12545e0 dota
extern INetworkService* g_pNetworkService;                                     // src: server.dll:0x12545e8 dota
extern INetworkClientService* g_pNetworkClientService;                         // src: server.dll:0x12545f0 dota
extern INetworkP2PService* g_pNetworkP2PService;                               // src: server.dll:0x12545f8 dota
extern INetworkServerService* g_pNetworkServerService;                         // src: server.dll:0x1254600 dota
extern ITextMessageMgr* g_pTextMessageMgr;                                     // src: server.dll:0x1254608 guess
extern IToolService* g_pToolService;                                           // src: server.dll:0x1254610 dota
extern IRenderService* g_pRenderService;                                       // src: server.dll:0x1254618 dota
extern IStatsService* g_pStatsService;                                         // src: server.dll:0x1254620 dota
extern IUserInfoChangeService* g_pUserInfoChangeService;                       // src: server.dll:0x1254628 guess
extern IVProfService* g_pVProfService;                                         // src: server.dll:0x1254630 dota
extern IInputService* g_pInputService;                                         // src: server.dll:0x1254638 dota
extern IMapListService* g_pMapListService;                                     // src: server.dll:0x1254640 dota
extern IGameUIService* g_pGameUIService;                                       // src: server.dll:0x1254648 dota
extern ISoundService* g_pSoundService;                                         // src: server.dll:0x1254650 dota
extern IBenchmarkService* g_pBenchmarkService;                                 // src: server.dll:0x1254658 dota
extern IVDebugService* g_pVDebugService;                                       // src: server.dll:0x1254660 guess
extern IKeyValueCache* g_pKeyValueCache;                                       // src: server.dll:0x1254668 dota
extern IGameResourceService* g_pGameResourceServiceClient;                     // src: server.dll:0x1254670 dota
extern IGameResourceService* g_pGameResourceServiceServer;                     // src: server.dll:0x1254678 dota
extern IVEngineClient2* g_pEngineClient;                                       // src: server.dll:0x12545a8 dota
extern IVEngineServer2* g_pEngineServer;                                       // src: server.dll:0x12545b0 dota; the game code goes through `engine` (0x12b5fb8)
extern INetworkStringTableContainer* g_pNetworkStringTableServer;              // src: server.dll:0x12545b8 dota
extern INetworkStringTableContainer* g_pNetworkStringTableClient;              // src: server.dll:0x12545c0 dota
extern IVPhysics2* g_pPhysics2;                                                // src: server.dll:0x1254548 ours
extern IVPhysics2Handles* g_pPhysics2Handles;                                  // src: server.dll:0x1254550 guess
extern IUploadGameStats* g_pServerUploadGameStats;                             // src: server.dll:0x12545d0 guess
extern IVREngineServer* g_pVREngineServer;                                     // src: server.dll:0x12543f8 ours
extern IWorkshopSetup* g_pWorkshopSetup;                                       // src: server.dll:0x1254680 guess
extern IModelDocUtils* g_pModelDocUtils;                                       // src: server.dll:0x1254400 dota
extern IAnimGraphEditorUtils* g_pAnimGraphEditorUtils;                         // src: server.dll:0x1254408 dota
extern IModelProcessingScriptInterface* g_pModelProcessingScriptInterface;     // src: server.dll:0x12542e0 guess
extern IExportSystem* g_pExportSystem;                                         // src: server.dll:0x1254558 dota
extern INavSystem* g_pNavSystem;                                               // src: server.dll:0x1254560 dota

#define INTERFACE_REG(pszName, pGlobal) { pszName, reinterpret_cast<void**>(&pGlobal) }

extern const InterfaceRegEntry_t s_InterfaceRegs[0x87] = {
    INTERFACE_REG("VApplication001", g_pApplication),
    INTERFACE_REG("VEngineCvar007", g_pCVar),
    INTERFACE_REG("VStringTokenSystem001", g_pStringTokenSystem),
    INTERFACE_REG("EventSystem001", g_pEventSystem),
    INTERFACE_REG("TestScriptMgr001", g_pTestScriptSystem),
    INTERFACE_REG("VProcessUtils002", g_pProcessUtils),
    INTERFACE_REG("Physics2 Interface Old v0.5", g_pPhysics2Old),
    INTERFACE_REG("VPhysX Interface ResourceMgr v0.1", g_pPhysics2ResourceManager),
    INTERFACE_REG("VBaseFileSystem011", g_pBaseFileSystem),
    INTERFACE_REG("VFileSystem017", g_pFullFileSystem),
    INTERFACE_REG("VNewAsyncFileSystem001", g_pAsyncFileSystem),
    INTERFACE_REG("ResourceSystem013", g_pResourceSystem),
    INTERFACE_REG("ResourceManifestRegistry001", g_pResourceManifestRegistry),
    INTERFACE_REG("ResourceHandleUtils001", g_pResourceHandleUtils),
    INTERFACE_REG("SchemaSystem_001", g_pSchemaSystem),
    INTERFACE_REG("ResourceCompilerSystem001", g_pResourceCompilerSystem),
    INTERFACE_REG("VMaterialSystem2_001", g_pMaterialSystem2),
    INTERFACE_REG("PostProcessingSystem_001", g_pPostProcessingSystem),
    INTERFACE_REG("InputSystemVersion001", g_pInputSystem),
    INTERFACE_REG("InputStackSystemVersion001", g_pInputStackSystem),
    INTERFACE_REG("RenderDeviceMgr001", g_pRenderDeviceMgr),
    INTERFACE_REG("RenderUtils_001", g_pRenderUtils),
    INTERFACE_REG("SoundSystem001", g_pSoundSystem),
    INTERFACE_REG("SoundOpSystemEdit001", g_pSoundOpSystemEdit),
    INTERFACE_REG("SoundOpSystem001", g_pSoundOpSystem),
    INTERFACE_REG("SteamAudio001", g_pSteamAudio),
    INTERFACE_REG("DebugTextureInfo001", g_pMaterialSystemDebugTextureInfo),
    INTERFACE_REG("VBAllocTracker001", g_VBAllocTracker),
    INTERFACE_REG("COLORCORRECTION_VERSION_1", colorcorrection),
    INTERFACE_REG("VP4003", g_pP4),
    INTERFACE_REG("VMDLLIB001", mdllib),
    INTERFACE_REG("QueuedLoaderVersion001", g_pQueuedLoader),
    INTERFACE_REG("VGUI_ivgui008", g_pVGui),
    INTERFACE_REG("VGUI_Input005", g_pVGuiInput),
    INTERFACE_REG("VGUI_Panel010", g_pVGuiPanel),
    INTERFACE_REG("VGUI_Surface032", g_pVGuiSurface),
    INTERFACE_REG("VGUI_Scheme010", g_pVGuiSchemeManager),
    INTERFACE_REG("VGUI_System010", g_pVGuiSystem),
    INTERFACE_REG("Localize_001", g_pLocalize),
    INTERFACE_REG("VMediaFoundation001", g_pMediaFoundation),
    INTERFACE_REG("VAvi001", g_pAVI),
    INTERFACE_REG("VBik001", g_pBIK),
    INTERFACE_REG("IQuickTime001", g_pQuickTime),
    INTERFACE_REG("MeshSystem001", g_pMeshSystem),
    INTERFACE_REG("MeshUtils001", g_pMeshUtils),
    INTERFACE_REG("RenderDevice003", g_pRenderDevice),
    INTERFACE_REG("VRenderDeviceSetupV001", g_pRenderDeviceSetup),
    INTERFACE_REG("RenderHardwareConfig002", g_pRenderHardwareConfig),
    INTERFACE_REG("SceneSystem_002", g_pSceneSystem),
    INTERFACE_REG("SceneUtils_001", g_pSceneUtils),
    INTERFACE_REG("WorldRendererMgr001", g_pWorldRendererMgr),
    INTERFACE_REG("RenderSystemSurface001", g_pVGuiRenderSurface),
    INTERFACE_REG("AssetSystem001", g_pAssetSystem),
    INTERFACE_REG("AssetSystemTest001", g_pAssetSystemTest),
    INTERFACE_REG("ParticleSystemMgr003", g_pParticleSystemMgr),
    INTERFACE_REG("VScriptManager010", g_pScriptManager),
    INTERFACE_REG("ToolScriptManager001", g_pToolScriptManager),
    INTERFACE_REG("PropertyEditorSystem_001", g_pPropertyEditorSystem),
    INTERFACE_REG("MATCHFRAMEWORK_001", g_pMatchFramework),
    INTERFACE_REG("PanoramaUIEngine001", g_pPanoramaUIEngine),
    INTERFACE_REG("PanoramaUIClient001", g_pPanoramaUIClient),
    INTERFACE_REG("PanoramaTextServices001", g_IUITextServices),
    INTERFACE_REG("ToolFramework2_002", g_pToolFramework2),
    INTERFACE_REG("WorldRendererBuilderMgr001", g_pWorldRendererBuilderMgr),
    INTERFACE_REG("PhysicsBuilderMgr001", g_pPhysicsBuilderMgr),
    INTERFACE_REG("VisBuilder_001", g_pVisBuilderMgr),
    INTERFACE_REG("EnvironmentMapBuilder_001", g_pEnvironmentMapBuilderMgr),
    INTERFACE_REG("BakedLODBuilderMgr001", g_pBakedLODBuilderMgr),
    INTERFACE_REG("DotaCardGameClient_001", g_pDotaCardGameClient),
    INTERFACE_REG("HelpSystem_001", g_pHelpSystem),
    INTERFACE_REG("ToolSceneNodeFactory_001", g_pToolSceneNodeFactory),
    INTERFACE_REG("EconItemToolModel_001", g_pEconItemToolModel),
    INTERFACE_REG("ToolGameSimulationSystem_001", g_pToolGameSimulationSystem),
    INTERFACE_REG("ToolGameSimulationDispatcher_001", g_pToolGameSimulationDispatcher),
    INTERFACE_REG("SchemaTestExternal_Two_001", g_pSchemaTestExternal_Two),
    INTERFACE_REG("SchemaTestExternal_One_001", g_pSchemaTestExternal_One),
    INTERFACE_REG("AnimationSystem_001", g_pAnimationSystem),
    INTERFACE_REG("AnimationSystemUtils_001", g_pAnimationSystemUtils),
    INTERFACE_REG("HammerMapLoader001", g_pHammerMapLoader),
    INTERFACE_REG("MaterialUtils_001", g_pMaterialSystem2Utils),
    INTERFACE_REG("FontManager_001", g_pFontManager),
    INTERFACE_REG("TextLayout_001", g_pTextLayout),
    INTERFACE_REG("AssetPreviewSystem_001", g_pAssetPreviewSystem),
    INTERFACE_REG("AssetBrowserSystem_001", g_pAssetBrowserSystem),
    INTERFACE_REG("VConComm001", g_pVConComm),
    INTERFACE_REG("ConfigurationSystem_001", g_pConfigurationSystem),
    INTERFACE_REG("MODEL_PROCESSING_SERVICES_INTERFACE_001", g_pModelProcessingServices),
    INTERFACE_REG("NetworkSystemVersion001", g_pNetworkSystem),
    INTERFACE_REG("NetworkSystemUtilsVersion001", g_pNetworkSystemUtils),
    INTERFACE_REG("NetworkMessagesVersion001", g_pNetworkMessages),
    INTERFACE_REG("FlattenedSerializersVersion001", g_pFlattenedSerializers),
    INTERFACE_REG("SerializedEntitiesVersion001", g_pSerializedEntities),
    INTERFACE_REG("Source2Client002", g_pSource2Client),
    INTERFACE_REG("Source2ClientUI001", g_pIClientUI),
    INTERFACE_REG("Source2ClientPrediction001", g_pClientSidePrediction),
    INTERFACE_REG("Source2Server001", g_pSource2Server),
    INTERFACE_REG("Source2ServerSerializers002", g_pSource2ServerSerializers),
    INTERFACE_REG("Source2Host001", g_pSource2Host),
    INTERFACE_REG("Source2GameClients001", g_pSource2GameClients),
    INTERFACE_REG("Source2GameEntities001", g_pSource2GameEntities),
    INTERFACE_REG("EngineServiceMgr001", g_pEngineServiceMgr),
    INTERFACE_REG("HostStateMgr001", g_pHostStateMgr),
    INTERFACE_REG("NetworkService_001", g_pNetworkService),
    INTERFACE_REG("NetworkClientService_001", g_pNetworkClientService),
    INTERFACE_REG("NetworkP2PService_001", g_pNetworkP2PService),
    INTERFACE_REG("NetworkServerService_001", g_pNetworkServerService),
    INTERFACE_REG("TextMessageMgr_001", g_pTextMessageMgr),
    INTERFACE_REG("ToolService_001", g_pToolService),
    INTERFACE_REG("RenderService_001", g_pRenderService),
    INTERFACE_REG("StatsService_001", g_pStatsService),
    INTERFACE_REG("UserInfoChangeService_001", g_pUserInfoChangeService),
    INTERFACE_REG("VProfService_001", g_pVProfService),
    INTERFACE_REG("InputService_001", g_pInputService),
    INTERFACE_REG("MapListService_001", g_pMapListService),
    INTERFACE_REG("GameUIService_001", g_pGameUIService),
    INTERFACE_REG("SoundService_001", g_pSoundService),
    INTERFACE_REG("BenchmarkService001", g_pBenchmarkService),
    INTERFACE_REG("VDebugService_001", g_pVDebugService),
    INTERFACE_REG("KeyValueCache001", g_pKeyValueCache),
    INTERFACE_REG("GameResourceServiceClientV001", g_pGameResourceServiceClient),
    INTERFACE_REG("GameResourceServiceServerV001", g_pGameResourceServiceServer),
    INTERFACE_REG("Source2EngineToClient001", g_pEngineClient),
    INTERFACE_REG("Source2EngineToServer001", g_pEngineServer),
    INTERFACE_REG("Source2EngineToServerStringTable001", g_pNetworkStringTableServer),
    INTERFACE_REG("Source2EngineToClientStringTable001", g_pNetworkStringTableClient),
    INTERFACE_REG("VPhysics2_Interface_001", g_pPhysics2),
    INTERFACE_REG("VPhysics2_Handle_Interface_001", g_pPhysics2Handles),
    INTERFACE_REG("ServerUploadGameStats001", g_pServerUploadGameStats),
    INTERFACE_REG("VR_001", g_pVREngineServer),
    INTERFACE_REG("WorkshopSetup001", g_pWorkshopSetup),
    INTERFACE_REG("ModelDocUtils001", g_pModelDocUtils),
    INTERFACE_REG("AnimGraphEditorUtils001", g_pAnimGraphEditorUtils),
    INTERFACE_REG("MODEL_PROCESSING_SCRIPT_INTERFACE_001", g_pModelProcessingScriptInterface),
    INTERFACE_REG("EXPORTSYSTEM_INTERFACE_VERSION_001", g_pExportSystem),
    INTERFACE_REG("NavSystem001", g_pNavSystem),
};

#undef INTERFACE_REG
