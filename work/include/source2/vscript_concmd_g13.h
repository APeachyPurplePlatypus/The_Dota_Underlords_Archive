#pragma once
// src: disasm server.dll:0x40e8f0 / client.dll:0x2cdd10 (83 B x2, script_dump_all),
//             server.dll:0x40e500 / client.dll:0x2cd8d0 (127 B x2, script_reload_code),
//             server.dll:0x40db50 / client.dll:0x2ccf20 (156 B x2, script_debug_toggle);
//      reads frozen source2/tier1/utlmemory.h read-only.
// Canonical Source 2 VScript console command handlers header.

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_command_args.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlmemory.h"
#include "source2/vscript/hscript.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

struct VScriptVariant_t {
    union {
        const char* m_pszString; // +0x00
        void* m_hScript;
        float m_flValue;
        bool m_bValue;
    };
    uint16_t m_nType;        // +0x08
    uint16_t m_nFlags;       // +0x0a

    explicit VScriptVariant_t(const char* pszStr) : m_pszString(pszStr), m_nType(0x1e), m_nFlags(0) {}
    // server.dll:0x3b8950: FIELD_FLOAT32 (1), FIELD_BOOLEAN (6), FIELD_HSCRIPT (0x1f)
    explicit VScriptVariant_t(void* hScript) : m_nType(0x1f), m_nFlags(0) { m_hScript = hScript; }
    explicit VScriptVariant_t(float flValue) : m_flValue(flValue), m_nType(1), m_nFlags(0) {}
    explicit VScriptVariant_t(bool bValue) : m_bValue(bValue), m_nType(6), m_nFlags(0) {}
    ~VScriptVariant_t() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(const_cast<char*>(m_pszString));
        }
    }
};
static_assert(sizeof(VScriptVariant_t) == 16, "VScriptVariant_t size");

class IVScriptVM {
public:
    virtual bool Init() = 0;                                                                         // slot 0 (+0x00)
    virtual void Shutdown() = 0;                                                                     // slot 1 (+0x08)
    virtual int GetLanguage() = 0;                                                                   // slot 2 (+0x10)
    virtual const char* GetLanguageName() = 0;                                                       // slot 3 (+0x18)
    virtual void* GetInternalVM() = 0;                                                               // slot 4 (+0x20)
    virtual void AddSearchPath(const char* pszSearchPath) = 0;                                       // slot 5 (+0x28)
    virtual void ClearTypeMap() = 0;                                                                 // slot 6 (+0x30)
    virtual void EnableLocalDiskAccess() = 0;                                                        // slot 7 (+0x38)
    virtual void ForwardConsoleCommand(const CCommandContext& ctx, const CCommand& args) = 0;        // slot 8 (+0x40)
    virtual bool Frame(float flSimTime) = 0;                                                         // slot 9 (+0x48)
    // MSVC groups overloaded virtuals at the first overload's slot in reverse declaration order:
    // Run(const char*, bool) -> slot 12 (+0x60), Run(void*, void*, bool) -> slot 11 (+0x58), Run(void*, bool) -> slot 10 (+0x50).
    virtual int Run(const char* pszScript, bool bWait) = 0;                                          // slot 12 (+0x60)
    virtual int Run(void* hScript, void* hScope, bool bWait) = 0;                                    // slot 11 (+0x58)
    virtual int Run(void* hScript, bool bWait) = 0;                                                  // slot 10 (+0x50)
    virtual void* CompileScript(const char* pszScript, const char* pszId = nullptr) = 0;             // slot 13 (+0x68)
    virtual void ReleaseScript(void* hScript) = 0;                                                   // slot 14 (+0x70)
    virtual void* CreateScope(const char* pszScope, void* hParent = nullptr) = 0;                    // slot 15 (+0x78)
    virtual void* ReferenceScope(void* hScope) = 0;                                                  // slot 16 (+0x80), returns the handle (client.dll:0xbf461c)
    virtual void ReleaseScope(void* hScope) = 0;                                                     // slot 17 (+0x88)
    virtual void* LookupFunction(const char* pszFunc, void* hScope, bool bRaw) = 0;                  // slot 18 (+0x90)
    virtual void ReleaseFunction(void* hFunc) = 0;                                                   // slot 19 (+0x98)
    virtual int ExecuteFunction(void* hFunc, VScriptVariant_t* pArgs, int nArgs,
                                void* pReturn, void* hScope, bool bWait) = 0;                        // slot 20 (+0xa0)
    virtual void RegisterFunction(void* pScriptFunction) = 0;                                        // slot 21 (+0xa8)
    virtual bool RegisterScriptClass(void* pClassDesc) = 0;                                          // slot 22 (+0xb0)
    virtual void* RegisterInstance(void* pDesc, void* pInstance) = 0;                                // slot 23 (+0xb8)
    virtual void SetInstanceUniqeId(void* hInstance, const char* pszId) = 0;                         // slot 24 (+0xc0)
    virtual void RemoveInstance(void* hInstance) = 0;                                                // slot 25 (+0xc8)
    virtual void* GetInstanceValue(void* hInstance, void* pExpectedType = nullptr) = 0;              // slot 26 (+0xd0)
    virtual bool GenerateUniqueKey(const char* pszRoot, char* pBuf, int nBufSize) = 0;               // slot 27 (+0xd8)
    virtual bool ValueExists(void* hScope, const char* pszKey) = 0;                                  // slot 28 (+0xe0)
    // MSVC reverses SetValue overloads: (const char*, const char*) -> slot 31, (const char*, Variant&) -> slot 30, (int, Variant&) -> slot 29.
    virtual bool SetValue(void* hScope, const char* pszKey, const char* pszValue) = 0;               // slot 31 (+0xf8)
    virtual bool SetValue(void* hScope, const char* pszKey, const VScriptVariant_t& value) = 0;      // slot 30 (+0xf0)
    virtual bool SetValue(void* hScope, int nIndex, const VScriptVariant_t& value) = 0;              // slot 29 (+0xe8)
    virtual bool SetEnumValue(void* hScope, const char* pszEnumName, const char* pszValueName,
                              int nValue, const char* pszDescription) = 0;                           // slot 32 (+0x100)
    virtual void CreateTable(VScriptVariant_t& table) = 0;                                           // slot 33 (+0x108)
    virtual bool IsTable(void* hScope) = 0;                                                          // slot 34 (+0x110)
    virtual int GetNumTableEntries(void* hScope) = 0;                                                // slot 35 (+0x118)
    virtual int GetNumElements(void* hScope) = 0;                                                    // slot 36 (+0x120)
    virtual int GetKeyValue(void* hScope, int nIterator, VScriptVariant_t* pKey,
                            VScriptVariant_t* pValue) = 0;                                           // slot 37 (+0x128)
    virtual int GetKeyValue2(void* hScope, int nIterator, VScriptVariant_t* pKey,
                             VScriptVariant_t* pValue) = 0;                                          // slot 38 (+0x130)
    // MSVC reverses GetValue overloads: (const char*) -> slot 40 (+0x140), (int) -> slot 39 (+0x138).
    virtual bool GetValue(void* hScope, const char* pszKey, VScriptVariant_t* pValue) = 0;           // slot 40 (+0x140)
    virtual bool GetValue(void* hScope, int nIndex, VScriptVariant_t* pValue) = 0;                   // slot 39 (+0x138)
    virtual bool GetScalarValue(void* hScope, VScriptVariant_t* pValue) = 0;                         // slot 41 (+0x148)
    virtual bool CopyVariantValue(const VScriptVariant_t* pSrc, VScriptVariant_t* pDst) = 0;         // slot 42 (+0x150) // src: guess - reads [rsi+8] type word
    virtual void ReleaseValue(VScriptVariant_t& value) = 0;                                          // slot 43 (+0x158)
    virtual bool ClearValue(void* hScope, const char* pszKey) = 0;                                   // slot 44 (+0x160)
    virtual void* CreateArray(VScriptVariant_t& arr) = 0;                                            // slot 45 (+0x168)
    virtual bool IsArray(void* hScope) = 0;                                                          // slot 46 (+0x170)
    virtual int GetArrayCount(void* hScope) = 0;                                                     // slot 47 (+0x178)
    virtual void ArrayAddToTail(void* hScope, const VScriptVariant_t& value) = 0;                    // slot 48 (+0x180)
    virtual void WriteState(void* pBuffer) = 0;                                                      // slot 49 (+0x188)
    virtual void ReadState(void* pBuffer) = 0;                                                       // slot 50 (+0x190)
    virtual void CollectGarbage(const char* pszUnk, bool bFull) = 0;                                 // slot 51 (+0x198)
    virtual void DumpState() = 0;                                                                    // slot 52 (+0x1a0)
    virtual void SetOutputCallback(void* pFunc) = 0;                                                 // slot 53 (+0x1a8)
    virtual void SetErrorCallback(void* pFunc) = 0;                                                  // slot 54 (+0x1b0)
    virtual bool RaiseException(const char* pszExceptionText) = 0;                                   // slot 55 (+0x1b8)
    virtual void* GetRootTable() = 0;                                                                // slot 56 (+0x1c0)
    virtual void* CopyHandle(void* hScope) = 0;                                                      // slot 57 (+0x1c8)
};

extern int LOG_VSCRIPT_CHANNEL;   // src: server.dll:0x125bac4, client.dll:0x11258e4
extern IVScriptVM* g_pVScriptVM;  // src: server.dll:0x125e668, client.dll:0x11284b8, client.dll:0x1131f98

extern bool VScriptReplaceClosures(const char* pszScriptName, HSCRIPT hScope); // src: server.dll:0x40d8a0, client.dll:0x2ccc70
extern void VScriptToggleDebugOverlay();                               // src: server.dll:0x40d6b0, client.dll:0x2cca80

void CC_VScript_DumpState(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_ReloadCode(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugToggle(const CCommandContext& ctx, const CCommand& args);
