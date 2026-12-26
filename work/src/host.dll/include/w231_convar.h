#pragma once
// src: RTTI .?AVConCommandBase@@ (host.dll COL 0x342ce8, vtable 0x2e7558), .?AVConVar@@ (COL 0x342d60,
//      vtable 0x2e75c8 + IConVar subobject vtable 0x2e7680), .?AVCPlaceholderConVar@@ (COL 0x342e38),
//      .?AVIConVar@@; str "%i %i %i %i", "ConVar(%s) defined with infinite float value (%s)\n" (ConVar::Create,
//      host.dll:0x2a2c90).
// Source 2 tier1 convar.h of this branch: the Source 1 (CS:GO-era) ConCommandBase / ConVar / IConVar classes with
// 64-bit flags. Slot order taken from the shipped vtables:
//   ConCommandBase: 0 ~dtor, 1 IsCommand (0x00c390 `mov al,1`), 2 IsBoundedVar (false here, true in the client's
//   CBoundedCvar_* / ConVar_m_pitch vtables), 3 IsFlagSet, 4 AddFlags, 5 RemoveFlags, 6 GetFlags, 7 GetName,
//   8 GetHelpText, 9 IsRegistered, 10 GetDLLIdentifier, 11 Create, 12 Init.
//   ConVar adds 13 GetFloat, 14 GetInt, 15 GetBool, 16 InternalSetValue, 17 InternalSetFloatValue,
//   18 InternalSetIntValue, 19 InternalSetColorValue, 20 ClampValue, 21 ChangeStringValue.
//   IConVar (MSVC lays overloads out in reverse): SetValue(Color), SetValue(int), SetValue(float),
//   SetValue(const char*), GetName, GetBaseName, IsFlagSet, GetSplitScreenPlayerSlot, AddFlags.
// Layout from ConVar::Create / ClampValue: m_pParent +0x38, m_pszDefaultValue +0x40, m_Value +0x48 (0x18 B),
// m_fMinVal +0x60, m_fMaxVal +0x64, m_bHasMin +0x68, m_bHasMax +0x69, m_fnChangeCallbacks +0x70; sizeof 0x88
// (scalar deleting dtor frees 0x88).

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// src: ConVar::ChangeStringValue host.dll:0x2a29a0 (`lea eax,[n+0x1f]; and eax,-16` around __chkstk/alloca, then
//      `(p + 16) & ~15`): tier0 platform.h 16-byte aligned stack allocation.
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))

#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/tier0_memalloc.h"

// ---- tier0 imports used by convar.cpp ----
extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
__declspec(dllimport) int V_sscanf(const char* buffer, const char* format, ...);         // src: imp:tier0.dll!V_sscanf
__declspec(dllimport) double V_atof(const char* str);                                    // src: imp:tier0.dll!V_atof
__declspec(dllimport) double V_atofloat64(const char* str);                              // src: imp:tier0.dll!V_atofloat64
__declspec(dllimport) int V_atoi(const char* str);                                       // src: imp:tier0.dll!V_atoi
__declspec(dllimport) void Warning(const char* pMsg, ...);                               // src: imp:tier0.dll!Warning
}

// ---- FCVAR flags (public/tier1/iconvar.h) ----
#define FCVAR_UNREGISTERED (1 << 0)            // src: ConCommandBase::Create `test r9b,1` (host.dll:0x2a2e9e)
#define FCVAR_NEVER_AS_STRING (1 << 12)        // src: InternalSetFloatValue `bt rax,0xc` (host.dll:0x2a32df)
#define FCVAR_RELOAD_MATERIALS (1 << 20)
#define FCVAR_RELOAD_TEXTURES (1 << 21)
#define FCVAR_MATERIAL_SYSTEM_THREAD (1 << 23)
#define FCVAR_MATERIAL_THREAD_MASK (FCVAR_RELOAD_MATERIALS | FCVAR_RELOAD_TEXTURES | FCVAR_MATERIAL_SYSTEM_THREAD) // 0xb00000

// ---- public/Color.h ----
class Color {
public:
    unsigned char _color[4];
};
static_assert(sizeof(Color) == 4, "Color size");

// ---- tier1 CUtlMemory / CUtlVector (Source 2 external-buffer flags in the high bits of m_nGrowSize) ----
// src: ConVar scalar dtor host.dll:0x2a2870 (`test eax,0xc0000000` before g_pMemAlloc->Free, twice: ~CUtlVector -> Purge
//      then ~CUtlMemory -> Purge)
template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = (1 << 30),
        EXTERNAL_CONST_BUFFER_MARKER = (1 << 31),
    };

    CUtlMemory() : m_pMemory(0), m_nAllocationCount(0), m_nGrowSize(0) {}
    ~CUtlMemory() { Purge(); }

    bool IsExternallyAllocated() const { return (m_nGrowSize & (EXTERNAL_BUFFER_MARKER | EXTERNAL_CONST_BUFFER_MARKER)) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free((void*)m_pMemory);
                m_pMemory = 0;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T, class A = CUtlMemory<T> >
class CUtlVector {
public:
    CUtlVector() : m_Size(0) {}
    ~CUtlVector() { Purge(); }

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            (&m_Memory.m_pMemory[i])->~T();
        }
        m_Size = 0;
    }
    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }
    int AddToTail(const T& src); // out of line (host.dll:0x27ebc0, ICF-shared with CUtlVector<void*>)

    int m_Size;
    A m_Memory;
};

// ---- public/appframework/IAppSystem.h (Source 2) ----
typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);
enum InitReturnVal_t { INIT_FAILED = 0, INIT_OK, INIT_LAST_VAL };
enum AppSystemTier_t { APP_SYSTEM_TIER0 = 0, APP_SYSTEM_TIER1, APP_SYSTEM_TIER2, APP_SYSTEM_TIER3, APP_SYSTEM_TIER_OTHER };
enum BuildType_t { kBuildTypeDebug = 0, kBuildTypeRelease = 1 };
struct AppSystemInfo_t;

class IAppSystem {
public:
    virtual bool Connect(CreateInterfaceFn factory) = 0;
    virtual void Disconnect() = 0;
    virtual void* QueryInterface(const char* pInterfaceName) = 0;
    virtual InitReturnVal_t Init() = 0;
    virtual void Shutdown() = 0;
    virtual void PreShutdown() = 0;
    virtual const AppSystemInfo_t* GetDependencies() = 0;
    virtual AppSystemTier_t GetTier() = 0;
    virtual void Reconnect(CreateInterfaceFn factory, const char* pInterfaceName) = 0;
    virtual bool IsSingleton() = 0;
    virtual BuildType_t GetBuildType() = 0;
};

// ---- public/tier1/iconvar.h ----
class IConVar;
class ConVar;
class ConCommand;
class ConCommandBase;
typedef int CVarDLLIdentifier_t;
typedef void (*FnChangeCallback_t)(IConVar* var, const char* pOldValue, float flOldValue);

struct CSplitScreenSlot {
    CSplitScreenSlot(int nSlot) : m_Data(nSlot) {}
    int m_Data;
};

class IConVar {
public:
    virtual void SetValue(const char* pValue) = 0;
    virtual void SetValue(float flValue) = 0;
    virtual void SetValue(int nValue) = 0;
    virtual void SetValue(Color value) = 0;
    virtual const char* GetName() const = 0;
    virtual const char* GetBaseName() const = 0;
    virtual bool IsFlagSet(int64_t nFlag) const = 0;
    virtual CSplitScreenSlot GetSplitScreenPlayerSlot() const = 0;
    virtual void AddFlags(int64_t flags) = 0;
};

// ---- public/icvar.h ----
// Slot checks against the shipped call sites (Source 2 IAppSystem has 11 slots):
//   +0x070 UnregisterConCommands, +0x0c0 CallGlobalChangeCallbacks, +0x118 RemoveSplitScreenConVars,
//   +0x130 IsMaterialThreadSetAllowed, +0x138/+0x140/+0x148 QueueMaterialThreadSetValue(float/int/const char*).
class IConsoleDisplayFunc;
class ICvarQuery;

class ICvar : public IAppSystem {
public:
    virtual CVarDLLIdentifier_t AllocateDLLIdentifier() = 0;
    virtual void RegisterConCommand(ConCommandBase* pCommandBase) = 0;
    virtual void UnregisterConCommand(ConCommandBase* pCommandBase) = 0;
    virtual void UnregisterConCommands(CVarDLLIdentifier_t id) = 0;
    virtual const char* GetCommandLineValue(const char* pVariableName) = 0;
    virtual ConCommandBase* FindCommandBase(const char* name) = 0;
    virtual const ConCommandBase* FindCommandBase(const char* name) const = 0;
    virtual ConVar* FindVar(const char* var_name) = 0;
    virtual const ConVar* FindVar(const char* var_name) const = 0;
    virtual ConCommand* FindCommand(const char* name) = 0;
    virtual const ConCommand* FindCommand(const char* name) const = 0;
    virtual void InstallGlobalChangeCallback(FnChangeCallback_t callback) = 0;
    virtual void RemoveGlobalChangeCallback(FnChangeCallback_t callback) = 0;
    virtual void CallGlobalChangeCallbacks(ConVar* var, const char* pOldString, float flOldValue) = 0;
    virtual void InstallConsoleDisplayFunc(IConsoleDisplayFunc* pDisplayFunc) = 0;
    virtual void RemoveConsoleDisplayFunc(IConsoleDisplayFunc* pDisplayFunc) = 0;
    virtual void ConsoleColorPrintf(const Color& clr, const char* pFormat, ...) const = 0;
    virtual void ConsolePrintf(const char* pFormat, ...) const = 0;
    virtual void ConsoleDPrintf(const char* pFormat, ...) const = 0;
    virtual void RevertFlaggedConVars(int nFlag) = 0;
    virtual void InstallCVarQuery(ICvarQuery* pQuery) = 0;
    virtual void SetMaxSplitScreenSlots(int nSlots) = 0;
    virtual int GetMaxSplitScreenSlots() const = 0;
    virtual void AddSplitScreenConVars() = 0;
    virtual void RemoveSplitScreenConVars(CVarDLLIdentifier_t id) = 0;
    virtual int GetConsoleDisplayFuncCount() const = 0;
    virtual void GetConsoleText(int nDisplayFuncIndex, char* pchText, size_t bufSize) const = 0;
    virtual bool IsMaterialThreadSetAllowed() const = 0;
    virtual void QueueMaterialThreadSetValue(ConVar* pConVar, const char* pValue) = 0;
    virtual void QueueMaterialThreadSetValue(ConVar* pConVar, int nValue) = 0;
    virtual void QueueMaterialThreadSetValue(ConVar* pConVar, float flValue) = 0;
};

extern ICvar* g_pCVar; // src: host.dll:0x3a7c88

// ---- public/tier1/convar.h ----
class IConCommandBaseAccessor {
public:
    virtual bool RegisterConCommandBase(ConCommandBase* pVar) = 0;
};

class ConCommandBase {
    friend class ConVar;

public:
    virtual ~ConCommandBase();
    virtual bool IsCommand() const;
    virtual bool IsBoundedVar() const;
    virtual bool IsFlagSet(int64_t flag) const;
    virtual void AddFlags(int64_t flags);
    virtual void RemoveFlags(int64_t flags);
    virtual int64_t GetFlags() const;
    virtual const char* GetName() const;
    virtual const char* GetHelpText() const;
    virtual bool IsRegistered() const;
    virtual CVarDLLIdentifier_t GetDLLIdentifier() const;

protected:
    virtual void Create(const char* pName, const char* pHelpString = 0, int64_t flags = 0);
    virtual void Init();

private:
    ConCommandBase* m_pNext; // +0x08
    bool m_bRegistered;      // +0x10
    const char* m_pszName;   // +0x18
    const char* m_pszHelpString; // +0x20
    int64_t m_nFlags;        // +0x28

protected:
    static ConCommandBase* s_pConCommandBases;     // src: host.dll:0x3a8fb0 (ConCommandBase::Create list head)
    static IConCommandBaseAccessor* s_pAccessor;   // src: host.dll:0x3a8fb8 (ConCommandBase::Create, Init)
};

// src: public/mathlib/mathlib.h (bit test on the float's exponent, `and eax,0x7f800000`)
inline bool IsFinite(const float& f) {
    return ((*reinterpret_cast<const uint32_t*>(&f) & 0x7F800000) != 0x7F800000);
}

struct CVValue_t {
    char* m_pszString;   // +0x00 (+0x48)
    int m_StringLength;  // +0x08 (+0x50)
    float m_fValue;      // +0x0c (+0x54)
    int m_nValue;        // +0x10 (+0x58)
};

class ConVar : public ConCommandBase, public IConVar {
public:
    virtual ~ConVar();

    virtual bool IsFlagSet(int64_t flag) const;
    virtual const char* GetHelpText() const;
    virtual bool IsRegistered() const;
    virtual const char* GetName() const;
    virtual const char* GetBaseName() const;
    virtual CSplitScreenSlot GetSplitScreenPlayerSlot() const;
    virtual void AddFlags(int64_t flags);
    virtual int64_t GetFlags() const;
    virtual bool IsCommand() const;

    virtual float GetFloat() const;
    virtual int GetInt() const;
    virtual bool GetBool() const;

    virtual void SetValue(const char* value);
    virtual void SetValue(float value);
    virtual void SetValue(int value);
    virtual void SetValue(Color value);

private:
    virtual void InternalSetValue(const char* value);
    virtual void InternalSetFloatValue(float fNewValue);
    virtual void InternalSetIntValue(int nValue);
    virtual void InternalSetColorValue(Color value);
    virtual bool ClampValue(float& value);
    virtual void ChangeStringValue(const char* tempVal, float flOldValue);

    void Create(const char* pName, const char* pDefaultValue, int64_t flags = 0, const char* pHelpString = 0,
                bool bMin = false, float fMin = 0.0, bool bMax = false, float fMax = 0.0, FnChangeCallback_t callback = 0);
    bool SetColorFromString(const char* value);

    ConVar* m_pParent;                             // +0x38
    const char* m_pszDefaultValue;                 // +0x40
    CVValue_t m_Value;                             // +0x48
    float m_fMinVal;                               // +0x60
    float m_fMaxVal;                               // +0x64
    bool m_bHasMin;                                // +0x68
    bool m_bHasMax;                                // +0x69
    CUtlVector<FnChangeCallback_t> m_fnChangeCallbacks; // +0x70
};
