#pragma once
// The interface registration table of client.dll, complete and in shipped order (135 entries, .rdata 0xcb75f0).
// Same strings, order, names and types as interface_regs_server.h (see there for the origin of the names); only the addresses differ.
// Check against the shipped module: python work/scripts/check_interface_regs.py
// Purpose: names the interface behind a global, and tells a link-time build that the addresses of these globals are taken.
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

extern IApplication* g_pApplication;                                           // src: client.dll:0x111bb40 dota
extern ICvar* g_pCVar;                                                         // src: client.dll:0x111bb48 dota
extern IStringTokenSystem* g_pStringTokenSystem;                               // src: client.dll:0x111bb50 ours
extern IEventSystem* g_pEventSystem;                                           // src: client.dll:0x111bbc0 csgo
extern ITestScriptSystem* g_pTestScriptSystem;                                 // src: client.dll:0x111bbc8 ours
extern IProcessUtils* g_pProcessUtils;                                         // src: client.dll:0x111bb58 dota
extern IPhysics2* g_pPhysics2Old;                                              // src: client.dll:0x111bb60 guess
extern IPhysics2ResourceManager* g_pPhysics2ResourceManager;                   // src: client.dll:0x111bbb8 csgo
extern IBaseFileSystem* g_pBaseFileSystem;                                     // src: client.dll:0x111bc28 guess
extern IFileSystem* g_pFullFileSystem;                                         // src: client.dll:0x111bc20 dota
extern IAsyncFileSystem* g_pAsyncFileSystem;                                   // src: client.dll:0x111bc30 dota
extern IResourceSystem* g_pResourceSystem;                                     // src: client.dll:0x111bc60 dota
extern IResourceManifestRegistry* g_pResourceManifestRegistry;                 // src: client.dll:0x111bc70 dota
extern IResourceHandleUtils* g_pResourceHandleUtils;                           // src: client.dll:0x111bc68 dota
extern ISchemaSystem* g_pSchemaSystem;                                         // src: client.dll:0x111bc50 dota
extern IResourceCompilerSystem* g_pResourceCompilerSystem;                     // src: client.dll:0x111bc58 dota
extern IMaterialSystem2* g_pMaterialSystem2;                                   // src: client.dll:0x111bc78 dota
extern IPostProcessingSystem* g_pPostProcessingSystem;                         // src: client.dll:0x111bc80 dota
extern IInputSystem* g_pInputSystem;                                           // src: client.dll:0x111bc88 dota
extern IInputStackSystem* g_pInputStackSystem;                                 // src: client.dll:0x111bc90 dota
extern IRenderDeviceMgr* g_pRenderDeviceMgr;                                   // src: client.dll:0x111bc18 dota
extern IRenderUtils* g_pRenderUtils;                                           // src: client.dll:0x111bd28 dota
extern ISoundSystem* g_pSoundSystem;                                           // src: client.dll:0x111bd30 dota
extern ISoundOpSystemEdit* g_pSoundOpSystemEdit;                               // src: client.dll:0x111bd38 dota
extern ISoundOpSystem* g_pSoundOpSystem;                                       // src: client.dll:0x111bd40 dota
extern ISteamAudio* g_pSteamAudio;                                             // src: client.dll:0x111bd48 dota
extern IDebugTextureInfo* g_pMaterialSystemDebugTextureInfo;                   // src: client.dll:0x111bc98 csgo
extern IVBAllocTracker* g_VBAllocTracker;                                      // src: client.dll:0x111bca0 csgo
extern IColorCorrectionSystem* colorcorrection;                                // src: client.dll:0x111bca8 csgo
extern IP4* g_pP4;                                                             // src: client.dll:0x111bcb0 dota
extern IMdlLib* mdllib;                                                        // src: client.dll:0x111bcb8 csgo
extern IQueuedLoader* g_pQueuedLoader;                                         // src: client.dll:0x111bcc0 csgo
extern vgui::IVGui* g_pVGui;                                                   // src: client.dll:0x111bd98 csgo
extern vgui::IInput* g_pVGuiInput;                                             // src: client.dll:0x111bd90 csgo
extern vgui::IPanel* g_pVGuiPanel;                                             // src: client.dll:0x111bda0 csgo
extern vgui::ISurface* g_pVGuiSurface;                                         // src: client.dll:0x111bd78 csgo
extern vgui::ISchemeManager* g_pVGuiSchemeManager;                             // src: client.dll:0x111bda8 csgo
extern vgui::ISystem* g_pVGuiSystem;                                           // src: client.dll:0x111bdb0 csgo
extern ILocalize* g_pLocalize;                                                 // src: client.dll:0x111bbe8 dota
extern IMediaFoundation* g_pMediaFoundation;                                   // src: client.dll:0x111bdb8 dota
extern IAvi* g_pAVI;                                                           // src: client.dll:0x111bdc0 dota
extern IBik* g_pBIK;                                                           // src: client.dll:0x111bdc8 dota
extern IQuickTime* g_pQuickTime;                                               // src: client.dll:0x111bdd0 guess
extern IMeshSystem* g_pMeshSystem;                                             // src: client.dll:0x111bd50 dota
extern IMeshUtils* g_pMeshUtils;                                               // src: client.dll:0x111bd58 dota
extern IRenderDevice* g_pRenderDevice;                                         // src: client.dll:0x111bd10 dota
extern IRenderDeviceSetup* g_pRenderDeviceSetup;                               // src: client.dll:0x111bd18 dota
extern IRenderHardwareConfig* g_pRenderHardwareConfig;                         // src: client.dll:0x111bd20 dota
extern ISceneSystem* g_pSceneSystem;                                           // src: client.dll:0x111bd68 dota
extern ISceneUtils* g_pSceneUtils;                                             // src: client.dll:0x111bd70 dota
extern IWorldRendererMgr* g_pWorldRendererMgr;                                 // src: client.dll:0x111bdd8 dota
extern IVGuiRenderSurface* g_pVGuiRenderSurface;                               // src: client.dll:0x111bd60 csgo
extern IAssetSystem* g_pAssetSystem;                                           // src: client.dll:0x111bc38 dota
extern IAssetSystemTest* g_pAssetSystemTest;                                   // src: client.dll:0x111bc40 dota
extern IParticleSystemMgr* g_pParticleSystemMgr;                               // src: client.dll:0x111be08 dota
extern IScriptManager* g_pScriptManager;                                       // src: client.dll:0x111bd80 dota
extern IToolScriptManager* g_pToolScriptManager;                               // src: client.dll:0x111bd88 guess
extern IPropertyEditorSystem* g_pPropertyEditorSystem;                         // src: client.dll:0x111bc48 dota
extern IMatchFramework* g_pMatchFramework;                                     // src: client.dll:0x111bcc8 dota
extern IPanoramaUIEngine* g_pPanoramaUIEngine;                                 // src: client.dll:0x111bcd8 dota
extern IPanoramaUIClient* g_pPanoramaUIClient;                                 // src: client.dll:0x111bce0 dota
extern panorama::IUITextServices* g_IUITextServices;                           // src: client.dll:0x111bce8 dota
extern IToolFramework2* g_pToolFramework2;                                     // src: client.dll:0x111be10 dota
extern IMapBuilderMgr* g_pWorldRendererBuilderMgr;                             // src: client.dll:0x111be38 guess
extern IMapBuilderMgr* g_pPhysicsBuilderMgr;                                   // src: client.dll:0x111be30 dota
extern IMapBuilderMgr* g_pVisBuilderMgr;                                       // src: client.dll:0x111be28 dota
extern IMapBuilderMgr* g_pEnvironmentMapBuilderMgr;                            // src: client.dll:0x111be20 guess
extern IMapBuilderMgr* g_pBakedLODBuilderMgr;                                  // src: client.dll:0x111be40 dota
extern IDotaCardGameClient* g_pDotaCardGameClient;                             // src: client.dll:0x111bb68 guess
extern IHelpSystem* g_pHelpSystem;                                             // src: client.dll:0x111bb70 dota
extern IToolSceneNodeFactory* g_pToolSceneNodeFactory;                         // src: client.dll:0x111bb78 dota
extern IEconItemToolModel* g_pEconItemToolModel;                               // src: client.dll:0x111bb80 dota
extern IToolGameSimulationSystem* g_pToolGameSimulationSystem;                 // src: client.dll:0x111bb88 guess
extern IToolGameSimulationDispatcher* g_pToolGameSimulationDispatcher;         // src: client.dll:0x111bb90 guess
extern ISchemaTestExternal_Two* g_pSchemaTestExternal_Two;                     // src: client.dll:0x111bb98 dota
extern ISchemaTestExternal_One* g_pSchemaTestExternal_One;                     // src: client.dll:0x111bba0 dota
extern IAnimationSystem* g_pAnimationSystem;                                   // src: client.dll:0x111bba8 dota
extern IAnimationSystemUtils* g_pAnimationSystemUtils;                         // src: client.dll:0x111bbb0 dota
extern IHammerMapLoader* g_pHammerMapLoader;                                   // src: client.dll:0x111be18 dota
extern IMaterialSystem2Utils* g_pMaterialSystem2Utils;                         // src: client.dll:0x111bbf0 dota
extern IFontManager* g_pFontManager;                                           // src: client.dll:0x111bbf8 dota
extern ITextLayout* g_pTextLayout;                                             // src: client.dll:0x111bc00 dota
extern IAssetPreviewSystem* g_pAssetPreviewSystem;                             // src: client.dll:0x111bc08 dota
extern IAssetBrowserSystem* g_pAssetBrowserSystem;                             // src: client.dll:0x111bc10 dota
extern IVConComm* g_pVConComm;                                                 // src: client.dll:0x111bcd0 dota
extern IConfigurationSystem* g_pConfigurationSystem;                           // src: client.dll:0x111bbd0 guess
extern IModelProcessingServices* g_pModelProcessingServices;                   // src: client.dll:0x111bbd8 dota
extern INetworkSystem* g_pNetworkSystem;                                       // src: client.dll:0x111bde0 dota
extern INetworkSystemUtils* g_pNetworkSystemUtils;                             // src: client.dll:0x111bde8 guess
extern INetworkMessages* g_pNetworkMessages;                                   // src: client.dll:0x111bdf0 dota
extern IFlattenedSerializers* g_pFlattenedSerializers;                         // src: client.dll:0x111bdf8 dota
extern ISerializedEntities* g_pSerializedEntities;                             // src: client.dll:0x111be00 dota
extern ISource2Client* g_pSource2Client;                                       // src: client.dll:0x111be68 dota
extern IClientUI* g_pIClientUI;                                                // src: client.dll:0x111be70 dota
extern IPrediction2* g_pClientSidePrediction;                                  // src: client.dll:0x111bec8 dota
extern ISource2Server* g_pSource2Server;                                       // src: client.dll:0x111be80 dota
extern ISource2ServerSerializers* g_pSource2ServerSerializers;                 // src: client.dll:0x111be88 guess
extern ISource2Host* g_pSource2Host;                                           // src: client.dll:0x111bea0 dota
extern ISource2GameClients* g_pSource2GameClients;                             // src: client.dll:0x111be90 dota
extern ISource2GameEntities* g_pSource2GameEntities;                           // src: client.dll:0x111be98 dota
extern IEngineServiceMgr* g_pEngineServiceMgr;                                 // src: client.dll:0x111bed8 dota
extern IHostStateMgr* g_pHostStateMgr;                                         // src: client.dll:0x111bee0 dota
extern INetworkService* g_pNetworkService;                                     // src: client.dll:0x111bee8 dota
extern INetworkClientService* g_pNetworkClientService;                         // src: client.dll:0x111bef0 dota
extern INetworkP2PService* g_pNetworkP2PService;                               // src: client.dll:0x111bef8 dota
extern INetworkServerService* g_pNetworkServerService;                         // src: client.dll:0x111bf00 dota
extern ITextMessageMgr* g_pTextMessageMgr;                                     // src: client.dll:0x111bf08 guess
extern IToolService* g_pToolService;                                           // src: client.dll:0x111bf10 dota
extern IRenderService* g_pRenderService;                                       // src: client.dll:0x111bf18 dota
extern IStatsService* g_pStatsService;                                         // src: client.dll:0x111bf20 dota
extern IUserInfoChangeService* g_pUserInfoChangeService;                       // src: client.dll:0x111bf28 guess
extern IVProfService* g_pVProfService;                                         // src: client.dll:0x111bf30 dota
extern IInputService* g_pInputService;                                         // src: client.dll:0x111bf38 dota
extern IMapListService* g_pMapListService;                                     // src: client.dll:0x111bf40 dota
extern IGameUIService* g_pGameUIService;                                       // src: client.dll:0x111bf48 dota
extern ISoundService* g_pSoundService;                                         // src: client.dll:0x111bf50 dota
extern IBenchmarkService* g_pBenchmarkService;                                 // src: client.dll:0x111bf58 dota
extern IVDebugService* g_pVDebugService;                                       // src: client.dll:0x111bf60 guess
extern IKeyValueCache* g_pKeyValueCache;                                       // src: client.dll:0x111bf68 dota
extern IGameResourceService* g_pGameResourceServiceClient;                     // src: client.dll:0x111bf70 dota
extern IGameResourceService* g_pGameResourceServiceServer;                     // src: client.dll:0x111bf78 dota
extern IVEngineClient2* g_pEngineClient;                                       // src: client.dll:0x111bea8 dota
extern IVEngineServer2* g_pEngineServer;                                       // src: client.dll:0x111beb0 dota; the game code goes through `engine` (0x12b5fb8)
extern INetworkStringTableContainer* g_pNetworkStringTableServer;              // src: client.dll:0x111beb8 dota
extern INetworkStringTableContainer* g_pNetworkStringTableClient;              // src: client.dll:0x111bec0 dota
extern IVPhysics2* g_pPhysics2;                                                // src: client.dll:0x111be48 ours
extern IVPhysics2Handles* g_pPhysics2Handles;                                  // src: client.dll:0x111be50 guess
extern IUploadGameStats* g_pServerUploadGameStats;                             // src: client.dll:0x111bed0 guess
extern IVREngineServer* g_pVREngineServer;                                     // src: client.dll:0x111bcf8 ours
extern IWorkshopSetup* g_pWorkshopSetup;                                       // src: client.dll:0x111bf80 guess
extern IModelDocUtils* g_pModelDocUtils;                                       // src: client.dll:0x111bd00 dota
extern IAnimGraphEditorUtils* g_pAnimGraphEditorUtils;                         // src: client.dll:0x111bd08 dota
extern IModelProcessingScriptInterface* g_pModelProcessingScriptInterface;     // src: client.dll:0x111bbe0 guess
extern IExportSystem* g_pExportSystem;                                         // src: client.dll:0x111be58 dota
extern INavSystem* g_pNavSystem;                                               // src: client.dll:0x111be60 dota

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
