// src: str "<%d:%llu>", "<%s:%s>", "<%s:%llu>" at client.dll:0xcb6210..0xcb6228
#include "source2/gcsdk_pbso_p18.h"
#include "source2/gcsdk_soid_render.h"
#include "source2/steamclientpublic.h"
#include "source2/tier1/numstr.h"

namespace GCSDK {

// src: guess - client.dll:0xa9a35f, 0xa9a401, 0xa9a429 and 0xa9a447 share one static guard.
static const auto GetSOIDTypes = []() -> SOIDTypeMap&
{
    static SOIDTypeMap types(DefLessFunc(int));
    return types;
};

const char* CSOIDProtoHelper::Render(char* buffer, CSOID soid)
{
    constexpr int bufferSize = 128;
    const char* name = nullptr;
    bool useSteamID = false;
    SOIDRenderFn render = nullptr;
    const uint32_t type = soid.m_type;
    const auto index = GetSOIDTypes().FindKey(type);
    if (index != SOIDTypeMap::InvalidIndex()) {
        name = GetSOIDTypes()[index].name;
        useSteamID = GetSOIDTypes()[index].useSteamID;
        render = GetSOIDTypes()[index].render;
    }

    if (render)
        render(soid.m_id, buffer);
    else if (!name)
        V_snprintf(buffer, bufferSize, "<%d:%llu>", type, soid.m_id);
    else if (useSteamID)
        V_snprintf(buffer, bufferSize, "<%s:%s>", name, CSteamID(soid.m_id).Render());
    else
        V_snprintf(buffer, bufferSize, "<%s:%llu>", name, soid.m_id);
    return buffer;
}

} // namespace GCSDK
