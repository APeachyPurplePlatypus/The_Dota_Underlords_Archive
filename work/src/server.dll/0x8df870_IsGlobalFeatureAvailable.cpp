// src: schema (global system triple virtual bool check +0x70/+0x78/+0x258), server.dll:0x8df870 (77 B)
#include <cstdint>

class IGlobalFeatureSystem_8df870
{
public:
    void** m_pVTable;

    bool IsReady()
    {
        typedef bool (*Fn)(IGlobalFeatureSystem_8df870*);
        return reinterpret_cast<Fn>(m_pVTable[0x70 / 8])(this);
    }

    bool IsActive()
    {
        typedef bool (*Fn)(IGlobalFeatureSystem_8df870*);
        return reinterpret_cast<Fn>(m_pVTable[0x78 / 8])(this);
    }

    bool IsFeatureEnabled()
    {
        typedef bool (*Fn)(IGlobalFeatureSystem_8df870*);
        return reinterpret_cast<Fn>(m_pVTable[0x258 / 8])(this);
    }
};

extern IGlobalFeatureSystem_8df870* g_pFeatureSystem8df870;

bool IsGlobalFeatureAvailable()
{
    return g_pFeatureSystem8df870 != nullptr
        && g_pFeatureSystem8df870->IsReady()
        && g_pFeatureSystem8df870->IsActive()
        && g_pFeatureSystem8df870->IsFeatureEnabled();
}
