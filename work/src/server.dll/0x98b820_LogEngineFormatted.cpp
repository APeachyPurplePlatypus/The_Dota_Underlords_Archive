// src: imp:tier0.dll!V_vsnprintf, engine vtable +0x188 (LogPrint), server.dll:0x98b820 (87 B)
#include <cstdarg>
#include <cstdint>

class IVEngineServerLog_98b820
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1a() = 0; virtual void Slot1b() = 0;
    virtual void Slot1c() = 0; virtual void Slot1d() = 0; virtual void Slot1e() = 0; virtual void Slot1f() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2a() = 0; virtual void Slot2b() = 0;
    virtual void Slot2c() = 0; virtual void Slot2d() = 0; virtual void Slot2e() = 0; virtual void Slot2f() = 0;
    virtual void Slot30() = 0;
    virtual void LogPrint(const char* pszMsg) = 0; // +0x188
};

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLenInCharacters, const char* pFormat, va_list params);
extern IVEngineServerLog_98b820* engine;
extern bool g_bEngineLogEnabled98b820;

void LogEngineFormatted(const char* pszFmt, ...)
{
    if (g_bEngineLogEnabled98b820)
    {
        char szBuffer[1024];
        va_list args;
        va_start(args, pszFmt);
        V_vsnprintf(szBuffer, sizeof(szBuffer), pszFmt, args);
        va_end(args);
        engine->LogPrint(szBuffer);
    }
}
