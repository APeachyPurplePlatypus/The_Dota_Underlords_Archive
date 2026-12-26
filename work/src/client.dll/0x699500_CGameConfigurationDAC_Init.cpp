// src: RTTI CGameConfigurationDAC + str "-tickrate"/"hostname"/"cl_clock_unhook"
// client.dll @ 0x699500, 304 B
#include <stdint.h>
#include <stddef.h>

#include "../../include/source2/tier0_commandline.h"
#include "../../include/source2/game_config_dac.h"

extern "C" __declspec(dllimport) const char* Plat_GetComputerName();

extern const float g_flMinTickRate;     // src: client.dll:0xecedfc
extern const float g_flOne;             // src: client.dll:0xeceb48

class IConfigConVar {
public:
    virtual void Vf0();                 // +0x00
    virtual void SetValue(const char*); // +0x18 (MSVC reverses overload order in vtable)
    virtual void SetValue(float);       // +0x10
    virtual void SetValue(int);         // +0x08

    uint8_t m_OpaqueConVarHead[0x40];   // +0x08..+0x48 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_pszString (+0x48)
    char* m_pszString;                  // +0x48
};
static_assert(offsetof(IConfigConVar, m_pszString) == 0x48, "IConfigConVar::m_pszString offset");

class ConVarRef {
public:
    ConVarRef(const char* name);        // src: client.dll:0xbf9740
    ~ConVarRef();                       // src: client.dll:0xbf98e0
    IConfigConVar* m_pConVar;           // +0x00
    IConfigConVar* m_pParentConVar;     // +0x08
};

extern void* g_pConVar1;   // src: client.dll:0x111bbd0
extern void* g_pConVar2;   // src: client.dll:0x111bb48

struct CDacConfigInitHelpers {
    static void RegisterConfigMode(int a, int b); // src: client.dll:0xbf9d30
    static void InitConfigSubsystemA();           // src: client.dll:0xc061f0
    static void InitConfigSubsystemB();           // src: client.dll:0x5e0cf0
    static void* GetConfigSubsystemC(int nMode);  // src: client.dll:0x638e30
    static void RegisterConfigSubsystemC(void* p);// src: client.dll:0x63aa10
};

int CGameConfigurationDAC::Init()
{
    BaseInit();
    m_flTickInterval = -1.0f;
    if (CommandLine()->CheckParm("-tickrate", nullptr)) {
        int nTickRate = CommandLine()->ParmValue("-tickrate", 0);
        if ((float)nTickRate > g_flMinTickRate)
            m_flTickInterval = g_flOne / (float)nTickRate;
    }
    CDacConfigInitHelpers::RegisterConfigMode(8, 0);
    if (g_pConVar1)
        CDacConfigInitHelpers::InitConfigSubsystemA();
    if (g_pConVar2)
        CDacConfigInitHelpers::RegisterConfigMode(0, 0);
    OnPostBaseInit();
    CDacConfigInitHelpers::InitConfigSubsystemB();

    ConVarRef hostname("hostname");
    char* psz = hostname.m_pParentConVar->m_pszString;
    if (*psz == 0) {
        const char* name = Plat_GetComputerName();
        hostname.m_pConVar->SetValue(name);
    }

    ConVarRef clock("cl_clock_unhook");
    clock.m_pConVar->SetValue(1);

    CDacConfigInitHelpers::RegisterConfigSubsystemC(CDacConfigInitHelpers::GetConfigSubsystemC(0));
    return 1;
}
