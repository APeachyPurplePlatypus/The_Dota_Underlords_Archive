// src: RTTI CPanoramaUIClient, client.dll:0x07be20
// src: guess - sets up the Panorama engine and starts its window subsystems.
#include "source2/client_panorama_ui_client.h"

panorama::IUIEngine* CPanoramaUIClient::Setup(const char* name, PlatWindow_t window) {
    if (!g_pPanoramaUIEngine) {
        Warning("PanoramaUIEngine interface not set up\n");
        return nullptr;
    }
    if (!g_pPanoramaUIEngine->Setup()) {
        Warning("PanoramaUIEngine setup failed\n");
        return nullptr;
    }

    auto* engine = g_pPanoramaUIEngine->GetUIEngine();
    panorama::SetUIEngine(engine);
    if (!g_pUIEngine) {
        Warning("Panorama engine not set\n");
        return nullptr;
    }
    if (!LoadPanoramaConfig())
        return nullptr;

    constexpr const char* fontDirectory = "panorama/fonts/";
    engine->RegisterCustomFontPath(fontDirectory);

    const auto getSettings = []() -> CPanoramaUISettings& {
        static CPanoramaUISettings settings;
        return settings;
    };
    getSettings().m_name = name;
    engine->StartupSubsystems(&getSettings(), window);
    return engine;
}
