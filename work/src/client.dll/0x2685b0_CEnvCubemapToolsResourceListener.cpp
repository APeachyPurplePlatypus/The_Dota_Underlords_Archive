// src: RTTI CEnvCubemapToolsResourceListener, client.dll:0x2685b0
#include "source2/client_cubemap_listener.h"

// src: guess - refresh cubemaps whose texture appears in the changed resources.
void CEnvCubemapToolsResourceListener::OnResourceChanges(const BodyResourceChange_t* changes, int count)
{
    constexpr uint64_t textureType = 'xetv';
    constexpr int ignoredChange = 3;
    constexpr const char* lockSource = R"(C:\buildworker\dac_rel_win64\build\src\game\shared\env_cubemap.cpp)";
    constexpr int lockLine = 322;
    constexpr int noSourceLine = -1;
    for (int i = 0; i < count; ++i) {
        const auto& change = changes[i];
        if (change.m_nChange == ignoredChange || change.m_nResourceType != textureType)
            continue;

        m_Mutex.Lock(lockSource, lockLine);
        for (auto index = m_Cubemaps.Head(); index != m_Cubemaps.InvalidIndex(); index = m_Cubemaps.Next(index)) {
            CBaseCubemap* cubemap = m_Cubemaps[index];
            if (reinterpret_cast<uint64_t>(cubemap->m_hTexture) == change.m_nResourceId)
                cubemap->RefreshTextureResources();
        }
        m_Mutex.Unlock(nullptr, noSourceLine);
    }
}
