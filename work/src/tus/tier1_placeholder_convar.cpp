// src: RTTI ConVar / ConCommandBase / IConVar (host.dll vtables 0x2e75c8, 0x2e7558), tier1/convar.cpp
//      str "%f", "%d", "%i %i %i %i", "ConVar(%s) defined with infinite float value (%s)\n"
// Source 2 tier1 ConVar methods, 3-DLL shared (host.dll 0x2a27c0..0x2a3421, server.dll/client.dll copies).
//   ConVar::~ConVar                     host.dll:0x2a27c0
//   ConVar scalar deleting destructor   host.dll:0x2a2870 (also slot 0 of CPlaceholderConVar's vtable)
//   ConVar::ChangeStringValue           host.dll:0x2a29a0
//   ConVar::Create                      host.dll:0x2a2c90 (inlines SetColorFromString and ConCommandBase::Create)
//   ConVar::InternalSetFloatValue       host.dll:0x2a3250
//   ConVar::InternalSetIntValue         host.dll:0x2a3330
// Recipe: area tier1, toolset 14.29.30037, profile valve, /fp:fast.

#include <float.h>
#define SOURCE2_NO_GLOBAL_NEW
// Source 2 tier1 console variables: IConVar, ICvar, ConCommandBase, ConVar, ConVarRef - the ONE shared SDK-form declaration
// (leg1, 2026-11-28; text moved from work/src/host.dll/include/w231_convar.h, which checked every slot against the shipped
// vtables, onto the shared containers; ConVarRef and the inline value accessors from work/src/client.dll/include/w220_convar*.h).
// The older partial declarations in ../concommand_base.h (+ _w74a / _w74b) describe the same classes with placeholder slots:
// do not include them together with this file; they are to be merged into it (see work/notes/shared-header-changes.md).
// src: RTTI .?AVConCommandBase@@ (host.dll COL 0x342ce8, vtable 0x2e7558), .?AVConVar@@ (COL 0x342d60,
//      vtable 0x2e75c8 + IConVar subobject vtable 0x2e7680), .?AVCPlaceholderConVar@@ (COL 0x342e38),
//      .?AVIConVar@@; str "%i %i %i %i", "ConVar(%s) defined with infinite float value (%s)\n" (ConVar::Create,
//      host.dll:0x2a2c90).
// Source 2 tier1 convar.h of this branch: the Source 1 (CS:GO-era) ConCommandBase / ConVar / IConVar classes with
// 64-bit flags. Slot order taken from the shipped vtables:
//   ConCommandBase: 0 ~dtor, 1 IsCommand (0x00c390 `mov al,1`), 2 IsBoundedVar (false here, true in the client's
//   CBoundedCvar_* / ConVar_m_pitch vtables), 3 IsFlagSet, 4 AddFlags, 5 RemoveFlags, 6 GetFlags, 7 GetName,
//   8 GetHelpText, 9 IsRegistered, 10 GetDLLIdentifier, 11 Create, 12 Init.
//   ConVar adds 13 GetFloatVirtualized, 14 GetIntVirtualized, 15 GetBoolVirtualized (guess names), 16 InternalSetValue, 17 InternalSetFloatValue,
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
#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))
#endif

#include "../../include/source2/tier0_memalloc.h"
class Color; // public/color.h (../color.h); only named in declarations here, so a TU that defines ConVar colour code includes it itself
#include "../../include/source2/appframework/iappsystem.h"
#include "../../include/source2/tier1/utlvector.h"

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

// ---- public/tier1/iconvar.h ----
class IConVar;
class ConVar;
class ConCommand;
class ConCommandBase;
typedef int CVarDLLIdentifier_t;
class ConVarRef;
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
    // src: public tier1/convar.cpp ConCommandBase::ConCommandBase(); expanded in the ConCommand / ConVar constructors
    //      in declaration order (server.dll:0xbdaa06..0xbdaa2b: +0x08, the two flags at +0x10 as one word, +0x18,
    //      +0x20, +0x28)
    ConCommandBase()
        : m_pNext(NULL), m_bRegistered(false), m_bRegistrationPending(false), m_pszName(NULL), m_pszHelpString(NULL),
          m_nFlags(0) {}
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
protected:
    bool m_bRegistrationPending;
private: // +0x11 guess: name; only its zero initialisation is seen (word store server.dll:0xbdaa17, client.dll:0xbf9652)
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
    typedef ConCommandBase BaseClass;

    // src: public tier1/convar.h / convar.cpp (Source SDK 2013): five constructors, each one call of Create
    //      (server.dll:0xbdad60, 0xbdade0, 0xbdae70, 0xbdaf10)
    ConVar(const char* pName, const char* pDefaultValue, int64_t flags = 0);
    ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString);
    ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString, bool bMin, float fMin,
           bool bMax, float fMax);
    ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString,
           FnChangeCallback_t callback);
    ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString, bool bMin, float fMin,
           bool bMax, float fMax, FnChangeCallback_t callback);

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

    // Slots 13..15: the virtual forms of the value accessors (host.dll:0x2a2f20 / 0x2a2f50 / 0x2a2ef0, three leaf
    // bodies reading m_pParent->m_Value; overridden by the client's bounded cvars).
    // guess: names (the public SDK branches differ here; these bodies are what GetFloat() / GetInt() / GetBool() inline to)
    virtual float GetFloatVirtualized() const;
    virtual int GetIntVirtualized() const;
    virtual bool GetBoolVirtualized() const;

    // src: public/tier1/convar.h FORCEINLINE_CVAR accessors: NOT virtual. Game code reads the value inline through a
    //      ConVar POINTER (client.dll:0x7a9d74 CAmmoDef::MaxCarry `mov rax,[rcx+0x38]; mov eax,[rax+0x58]`), which a
    //      virtual accessor could not give.
    float GetFloat() const;
    int GetInt() const;
    bool GetBool() const { return !!GetInt(); }

    virtual void SetValue(const char* value);
    virtual void SetValue(float value);
    virtual void SetValue(int value);
    virtual void SetValue(Color value);

    // src: public/tier1/convar.h inline value accessors (shipped inline at every game caller: `mov rax,[cvar+0x38]; mov eax,[rax+0x58]`,
    //      str "FCVAR_NEVER_AS_STRING")
    // src: public/tier1/convar.h (CS:GO-era): adds a change callback, optionally calling it at once
    void InstallChangeCallback(FnChangeCallback_t callback, bool bInvoke = true);

    const char* GetString() const;
    const char* GetDefault() const { return m_pParent->m_pszDefaultValue; }

private:
    friend class ConVarRef;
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

inline float ConVar::GetFloat() const { return m_pParent->m_Value.m_fValue; }
inline int ConVar::GetInt() const { return m_pParent->m_Value.m_nValue; }
inline float ConVar::GetFloatVirtualized() const { return GetFloat(); }
inline int ConVar::GetIntVirtualized() const { return GetInt(); }
inline bool ConVar::GetBoolVirtualized() const { return GetBool(); }
inline const char* ConVar::GetString() const {
    if (m_nFlags & FCVAR_NEVER_AS_STRING)
        return "FCVAR_NEVER_AS_STRING";
    const char* str = m_pParent->m_Value.m_pszString;
    return str ? str : "";
}

// ---- ConCommand (public tier1/convar.h; Source 2 form with a callback vector) ----
// src: RTTI .?AVConCommand@@ (vtable server.dll:0xc7b600); constructors server.dll:0xbda840 (FnCommandCallback_t, 50
//      callers), 0xbda9f0 (FnCommandCallbackV1_t, 4 callers), 0xbdabb0 (ICommandCallback*); member offsets from those bodies: completion callback +0x30, two flag bits +0x38,
//      callback vector +0x40 (16-byte entries: pointer + three flag bits), m_pParent +0x58.
// NOTE: concommand.h declares the same class on its own reduced ConCommandBase (for CON_COMMAND users); the two
//       headers are not included together and are to be merged into this one.
class CUtlString;
struct CCommandContext;
struct CCommand;
class ICommandCallback;
class ICommandCompletionCallback;

typedef void (*FnCommandCallback_t)(const CCommandContext& context, const CCommand& command);
typedef void (*FnCommandCallbackV1_t)(void);
typedef void (*FnCommandCallbackV2_t)(const CCommand& command);
typedef int (*FnCommandCompletionCallback)(const char* partial, CUtlVector<CUtlString>& commands);

// src: public tier1/convar.h ICommandCallback; ConCommand::Dispatch calls virtual slot 0 with (context, command)
//      (server.dll:0xbdba67..0xbdba73)
class ICommandCallback {
public:
    virtual void CommandCallback(const CCommandContext& context, const CCommand& command) = 0;
};

// src: server.dll:0x095180 (the default completion function stored when none is given)
int DefaultCompletionFunc(const char* partial, CUtlVector<CUtlString>& commands);

class ConCommand : public ConCommandBase {
public:
    typedef ConCommandBase BaseClass;

    ConCommand(const char* pName, FnCommandCallback_t callback, const char* pHelpString = 0, int64_t flags = 0,
               FnCommandCompletionCallback completionFunc = 0);
    ConCommand(const char* pName, FnCommandCallbackV1_t callback, const char* pHelpString = 0, int64_t flags = 0,
               FnCommandCompletionCallback completionFunc = 0);
    ConCommand(const char* pName, ICommandCallback* pCallback, const char* pHelpString = 0, int64_t flags = 0,
               ICommandCompletionCallback* pCommandCompletionCallback = 0);

    virtual ~ConCommand();

    virtual bool IsCommand() const;

    virtual int AutoCompleteSuggest(const char* partial, CUtlVector<CUtlString>& commands);

    virtual bool CanAutoComplete();

    // Invoke the function
    virtual void Dispatch(const CCommandContext& context, const CCommand& command);

private:
    union {
        FnCommandCompletionCallback m_fnCompletionCallback;
        ICommandCompletionCallback* m_pCommandCompletionCallback;
    };

    bool m_bHasCompletionCallback : 1;
    bool m_bUsingCommandCompletionInterface : 1;

    struct ConCommandCB {
        // Call this function when executing the command
        union {
            void* m_fnCallbackAny;
            FnCommandCallback_t m_fnCommandCallback;
            FnCommandCallbackV1_t m_fnCommandCallbackV1;
            FnCommandCallbackV2_t m_fnCommandCallbackV2;
            ICommandCallback* m_pCommandCallback;
        };

        // src: ConCommand::Dispatch server.dll:0xbdba54..0xbdba98: bit 0 = interface pointer (virtual slot 0 called
        //      with context and command), bit 1 = callback called without arguments (FnCommandCallbackV1_t), bit 2 =
        //      callback called with the command only (FnCommandCallbackV2_t), none = context and command. The
        //      constructors set bit 0 (0xbdac25), bit 1 (0xbdaa75) or none (0xbda8ca).
        bool m_bUsingCommandCallbackInterface : 1;
        bool m_bUsingV1CommandCallback : 1;
        bool m_bUsingV2CommandCallback : 1;
    };
    CUtlVector<ConCommandCB> m_Callbacks; // +0x40

    ConCommand* m_pParent; // +0x58
};
static_assert(sizeof(ConCommand) == 0x60, "ConCommand size");

// src: tier1 convar.cpp ConVarRef (client.dll 0xbf9740 ConVarRef(const char*) -> Init(pName, false) at 0xbfa2f0;
//      0xbf98e0 removes the reference from the console placeholder list on destruction). SetValue(const char*) /
//      SetValue(float) dispatch through IConVar slots 3 (+0x18) / 2 (+0x10); GetFloat reads the state's m_fValue.
class ConVarRef {
public:
    explicit ConVarRef(const char* pName); // src: client.dll:0xbf9740
    ~ConVarRef();                          // src: client.dll:0xbf98e0

    void SetValue(const char* pValue) { m_pConVar->SetValue(pValue); }
    void SetValue(float flValue) { m_pConVar->SetValue(flValue); }
    // public SDK FORCEINLINE_CVAR forms (client.dll:0x209190 "r_grass_quality", 0x209240 "r_dota_normal_maps")
    void SetValue(int nValue) { m_pConVar->SetValue(nValue); }
    void SetValue(bool bValue) { m_pConVar->SetValue(bValue ? 1 : 0); }
    float GetFloat() const { return m_pConVarState->m_Value.m_fValue; }

    IConVar* m_pConVar;     // +0x00
    ConVar* m_pConVarState; // +0x08
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");


ConCommandBase::~ConCommandBase() {
}

void ConCommandBase::Create(const char* pName, const char* pHelpString, int64_t flags) {
    static const char* empty_string = "";

    m_bRegistered = false;

    // Name should be static data
    m_pszName = pName;
    m_pszHelpString = pHelpString ? pHelpString : empty_string;

    m_nFlags = flags;

    if (!(m_nFlags & FCVAR_UNREGISTERED)) {
        m_pNext = s_pConCommandBases;
        s_pConCommandBases = this;
    } else {
        // It's unregistered
        m_pNext = NULL;
    }

    // If s_pAccessor is already set (this ConVar is not a global variable),
    //  register it.
    if (s_pAccessor) {
        Init();
    }
}

ConVar::~ConVar() {
    if (m_Value.m_pszString) {
        delete[] m_Value.m_pszString;
        m_Value.m_pszString = NULL;
    }
}

void ConVar::ChangeStringValue(const char* tempVal, float flOldValue) {
    char* pszOldValue = (char*)stackalloc(m_Value.m_StringLength);
    memcpy(pszOldValue, m_Value.m_pszString, m_Value.m_StringLength);

    int len = (int)strlen(tempVal) + 1;

    if (len > m_Value.m_StringLength) {
        if (m_Value.m_pszString) {
            delete[] m_Value.m_pszString;
        }

        m_Value.m_pszString = new char[len];
        m_Value.m_StringLength = len;
    }

    memcpy(m_Value.m_pszString, tempVal, len);

    // Invoke any necessary callback function
    for (int i = 0; i < m_fnChangeCallbacks.Count(); i++) {
        m_fnChangeCallbacks[i](this, pszOldValue, flOldValue);
    }

    if (g_pCVar) {
        g_pCVar->CallGlobalChangeCallbacks(this, pszOldValue, flOldValue);
    }
}

// src: server.dll:0xbdbe00, client.dll:0xbfa790 (190 B each; str "InstallChangeCallback called with NULL callback,
//      ignoring!!!\n"); public SDK tier1/convar.cpp (CS:GO-era). host.dll has no caller, so its linker dropped the function
//      there, but it is part of this translation unit: it is the second AddToTail call site of the callback vector,
//      which is why ConVar::Create calls the out-of-line CUtlVector<FnChangeCallback_t>::AddToTail (host.dll:0x27ebc0,
//      server.dll / client.dll twins) instead of inlining it.
void ConVar::InstallChangeCallback(FnChangeCallback_t callback, bool bInvoke) {
    if (!callback) {
        Warning("InstallChangeCallback called with NULL callback, ignoring!!!\n");
        return;
    }

    if (m_pParent->m_fnChangeCallbacks.Find(callback) != m_pParent->m_fnChangeCallbacks.InvalidIndex()) {
        // Same ptr added twice, sigh...
        Warning("InstallChangeCallback ignoring duplicate change callback!!!\n");
        return;
    }

    m_pParent->m_fnChangeCallbacks.AddToTail(callback);

    // Call it immediately to set the initial value...
    if (bInvoke) {
        callback(this, m_Value.m_pszString, m_Value.m_fValue);
    }
}

bool ConVar::SetColorFromString(const char* value) {
    bool bColor = false;

    // Try pulling RGBA color values out of the string.
    int nRGBA[4];
    int nParamsRead = V_sscanf(value, "%i %i %i %i", &(nRGBA[0]), &(nRGBA[1]), &(nRGBA[2]), &(nRGBA[3]));

    if (nParamsRead >= 3) {
        // This is probably a color!
        if (nParamsRead == 3) {
            // Assume they wanted full alpha.
            nRGBA[3] = 255;
        }

        if (nRGBA[0] >= 0 && nRGBA[0] <= 255 &&
            nRGBA[1] >= 0 && nRGBA[1] <= 255 &&
            nRGBA[2] >= 0 && nRGBA[2] <= 255 &&
            nRGBA[3] >= 0 && nRGBA[3] <= 255) {
            // This is definitely a color!
            bColor = true;

            // Stuff all the values into each byte of our int.
            unsigned char* pColorElement = ((unsigned char*)&m_Value.m_nValue);
            pColorElement[0] = nRGBA[0];
            pColorElement[1] = nRGBA[1];
            pColorElement[2] = nRGBA[2];
            pColorElement[3] = nRGBA[3];

            // Copy that value into our float.
            m_Value.m_fValue = (float)(m_Value.m_nValue);
        }
    }

    return bColor;
}

//-----------------------------------------------------------------------------
// Purpose:
// Input  : *value -
//-----------------------------------------------------------------------------
// src: public tier1/convar.cpp ConVar::InternalSetValue (CS:GO-era form: material-thread queueing, colour strings,
//      double parse); server.dll:0xbdc0d0 (519 B); str "Warning:  %s = '%s' is infinite, clamping value.\n"
void ConVar::InternalSetValue(const char* value) {
    if (IsFlagSet(FCVAR_MATERIAL_THREAD_MASK)) {
        if (g_pCVar && !g_pCVar->IsMaterialThreadSetAllowed()) {
            g_pCVar->QueueMaterialThreadSetValue(this, value);
            return;
        }
    }

    char tempVal[32];
    const char* val;

    float flOldValue = m_Value.m_fValue;

    val = value;
    if (!value)
        val = "";

    if (!SetColorFromString(value)) {
        // Not a color, do the standard thing
        double dblValue = V_atofloat64(value); // Use the double parse so that large values like 16777217 work
        if (!IsFinite((float)dblValue)) {
            Warning("Warning:  %s = '%s' is infinite, clamping value.\n", GetName(), value);
            dblValue = FLT_MAX;
        }

        float fNewValue = (float)dblValue;
        if (ClampValue(fNewValue)) {
            dblValue = fNewValue;
            V_snprintf(tempVal, sizeof(tempVal), "%f", dblValue);
            val = tempVal;
        }

        // Redetermine value
        m_Value.m_fValue = (float)dblValue;
        m_Value.m_nValue = (int)dblValue;
    }

    if (!(m_nFlags & FCVAR_NEVER_AS_STRING)) {
        ChangeStringValue(val, flOldValue);
    }
}

void ConVar::InternalSetFloatValue(float fNewValue) {
    if (fNewValue == m_Value.m_fValue) {
        return;
    }

    if (IsFlagSet(FCVAR_MATERIAL_THREAD_MASK)) {
        if (g_pCVar && !g_pCVar->IsMaterialThreadSetAllowed()) {
            g_pCVar->QueueMaterialThreadSetValue(this, fNewValue);
            return;
        }
    }

    // Check bounds
    ClampValue(fNewValue);

    float flOldValue = m_Value.m_fValue;
    m_Value.m_fValue = fNewValue;
    m_Value.m_nValue = (int)fNewValue;

    if (!(m_nFlags & FCVAR_NEVER_AS_STRING)) {
        char tempVal[32];
        V_snprintf(tempVal, sizeof(tempVal), "%f", m_Value.m_fValue);
        ChangeStringValue(tempVal, flOldValue);
    }
}

void ConVar::InternalSetIntValue(int nValue) {
    if (nValue == m_Value.m_nValue && (float)nValue == m_Value.m_fValue) {
        return;
    }

    if (IsFlagSet(FCVAR_MATERIAL_THREAD_MASK)) {
        if (g_pCVar && !g_pCVar->IsMaterialThreadSetAllowed()) {
            g_pCVar->QueueMaterialThreadSetValue(this, nValue);
            return;
        }
    }

    float fValue = (float)nValue;
    if (ClampValue(fValue)) {
        nValue = (int)(fValue);
    }

    // Redetermine value
    float flOldValue = m_Value.m_fValue;
    m_Value.m_fValue = fValue;
    m_Value.m_nValue = nValue;

    if (!(m_nFlags & FCVAR_NEVER_AS_STRING)) {
        char tempVal[32];
        V_snprintf(tempVal, sizeof(tempVal), "%d", m_Value.m_nValue);
        ChangeStringValue(tempVal, flOldValue);
    }
}

void ConVar::Create(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString,
                    bool bMin, float fMin, bool bMax, float fMax, FnChangeCallback_t callback) {
    static const char* empty_string = "";

    m_pParent = this;

    // Name should be static data
    m_pszDefaultValue = pDefaultValue ? pDefaultValue : empty_string;

    m_bHasMin = bMin;
    m_fMinVal = fMin;
    m_bHasMax = bMax;
    m_fMaxVal = fMax;

    if (callback) {
        m_fnChangeCallbacks.AddToTail(callback);
    }

    m_Value.m_StringLength = strlen(m_pszDefaultValue) + 1;
    m_Value.m_pszString = new char[m_Value.m_StringLength];
    memcpy(m_Value.m_pszString, m_pszDefaultValue, m_Value.m_StringLength);

    if (!SetColorFromString(m_Value.m_pszString)) {
        float flValue = (float)V_atof(m_Value.m_pszString);
        m_Value.m_fValue = flValue;
        if (!IsFinite(flValue)) {
            Warning("ConVar(%s) defined with infinite float value (%s)\n", pName, m_Value.m_pszString);
            m_Value.m_fValue = FLT_MAX;
        }
        m_Value.m_nValue = V_atoi(m_Value.m_pszString);
    }

    ConCommandBase::Create(pName, pHelpString, flags);
}

//-----------------------------------------------------------------------------
// Various constructors
//-----------------------------------------------------------------------------
// src: public tier1/convar.cpp (Source SDK 2013); server.dll:0xbdaf10 / 0xbdad60 / 0xbdae70 / 0xbdade0
ConVar::ConVar(const char* pName, const char* pDefaultValue, int64_t flags /* = 0 */) {
    Create(pName, pDefaultValue, flags);
}

ConVar::ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString) {
    Create(pName, pDefaultValue, flags, pHelpString);
}

ConVar::ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString, bool bMin,
               float fMin, bool bMax, float fMax) {
    Create(pName, pDefaultValue, flags, pHelpString, bMin, fMin, bMax, fMax);
}

ConVar::ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString,
               FnChangeCallback_t callback) {
    Create(pName, pDefaultValue, flags, pHelpString, false, 0.0, false, 0.0, callback);
}

ConVar::ConVar(const char* pName, const char* pDefaultValue, int64_t flags, const char* pHelpString, bool bMin,
               float fMin, bool bMax, float fMax, FnChangeCallback_t callback) {
    Create(pName, pDefaultValue, flags, pHelpString, bMin, fMin, bMax, fMax, callback);
}

//-----------------------------------------------------------------------------
// Constructs a console command
//-----------------------------------------------------------------------------
// src: public tier1/convar.cpp ConCommand constructors (Source 2 form: the callback goes into m_Callbacks);
//      server.dll:0xbda840 (420 B, context + command callback), 0xbda9f0 (433 B, callback without arguments),
//      0xbdabb0 (417 B, callback interface)
ConCommand::ConCommand(const char* pName, FnCommandCallback_t callback, const char* pHelpString /*= 0*/,
                       int64_t flags /*= 0*/, FnCommandCompletionCallback completionFunc /*= 0*/) {
    m_fnCompletionCallback = completionFunc ? completionFunc : DefaultCompletionFunc;
    m_bHasCompletionCallback = completionFunc != 0 ? true : false;
    m_bUsingCommandCompletionInterface = false;

    // Add the callback
    if (callback) {
        ConCommandCB cb;
        cb.m_fnCommandCallback = callback;
        cb.m_bUsingV1CommandCallback = false;
        cb.m_bUsingV2CommandCallback = false;
        cb.m_bUsingCommandCallbackInterface = false;
        m_Callbacks.AddToTail(cb);
    }

    m_pParent = this;

    // Setup the rest
    BaseClass::Create(pName, pHelpString, flags);
}

ConCommand::ConCommand(const char* pName, FnCommandCallbackV1_t callback, const char* pHelpString /*= 0*/,
                       int64_t flags /*= 0*/, FnCommandCompletionCallback completionFunc /*= 0*/) {
    m_fnCompletionCallback = completionFunc ? completionFunc : DefaultCompletionFunc;
    m_bHasCompletionCallback = completionFunc != 0 ? true : false;
    m_bUsingCommandCompletionInterface = false;

    // Add the callback
    if (callback) {
        ConCommandCB cb;
        cb.m_fnCommandCallbackV1 = callback;
        cb.m_bUsingV1CommandCallback = true;
        cb.m_bUsingV2CommandCallback = false;
        cb.m_bUsingCommandCallbackInterface = false;
        m_Callbacks.AddToTail(cb);
    }

    m_pParent = this;

    // Setup the rest
    BaseClass::Create(pName, pHelpString, flags);
}

ConCommand::ConCommand(const char* pName, ICommandCallback* pCallback, const char* pHelpString /*= 0*/,
                       int64_t flags /*= 0*/, ICommandCompletionCallback* pCompletionCallback /*= 0*/) {
    m_pCommandCompletionCallback = pCompletionCallback;
    m_bHasCompletionCallback = (pCompletionCallback != 0);
    m_bUsingCommandCompletionInterface = true;

    // Add the callback iface
    if (pCallback) {
        ConCommandCB cb;
        cb.m_pCommandCallback = pCallback;
        cb.m_bUsingV1CommandCallback = false;
        cb.m_bUsingV2CommandCallback = false;
        cb.m_bUsingCommandCallbackInterface = true;
        m_Callbacks.AddToTail(cb);
    }

    m_pParent = this;

    // Setup the rest
    BaseClass::Create(pName, pHelpString, flags);
}

//-----------------------------------------------------------------------------
// Placeholder variables that a ConVarRef points at while it has no real one
//-----------------------------------------------------------------------------
// src: RTTI CPlaceholderConVar (vtable host.dll:0x2e76d0); constructor host.dll:0x2a24f0 (sets the byte at +0x11)
class CPlaceholderConVar : public ConVar {
public:
    explicit CPlaceholderConVar(const char* pName);
};

// src: str "<unconnected>"; ConVarRef::Init (host.dll:0x2a2fc0) expands this accessor twice. The atexit destructor of the
//      object 0x3a90f0 is host.dll:0x2cc3d0 (190 B). guess: names
ConVar* GetUnconnectedConVar() {
    static CPlaceholderConVar s_UnconnectedConVar("<unconnected>");
    return &s_UnconnectedConVar;
}

// src: str "<deferred>"; used by ConVarRef::Init while g_pCVar is not connected. The atexit destructor of the object
//      0x3a9180 is host.dll:0x2cc310 (190 B). guess: names
ConVar* GetDeferredConVar() {
    static CPlaceholderConVar s_DeferredConVar("<deferred>");
    return &s_DeferredConVar;
}

CPlaceholderConVar::CPlaceholderConVar(const char* pName)
    : ConVar(pName, "0", 0) {
    m_bRegistrationPending = true;
}
