#pragma once
#define SOURCE2_TIER1_CONVAR_DEFINED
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
#include "splitscreenslot.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// src: ConVar::ChangeStringValue host.dll:0x2a29a0 (`lea eax,[n+0x1f]; and eax,-16` around __chkstk/alloca, then
//      `(p + 16) & ~15`): tier0 platform.h 16-byte aligned stack allocation.
#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))
#endif

#include "../tier0_memalloc.h"
class Color; // public/color.h (../color.h); only named in declarations here, so a TU that defines ConVar colour code includes it itself
#include "../appframework/iappsystem.h"
#include "utlvector.h"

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
    bool m_bRegistrationPending; // +0x11 guess: name; only its zero initialisation is seen (word store server.dll:0xbdaa17, client.dll:0xbf9652)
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
    // src: public/tier1/convar.h (CS:GO-era): adds/removes a change callback
    void InstallChangeCallback(FnChangeCallback_t callback, bool bInvoke = true);
    void RemoveChangeCallback(FnChangeCallback_t callback);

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
    ConVarRef(const char* pName, bool bIgnoreMissing); // src: client.dll:0xbf9760
    ~ConVarRef();                          // src: client.dll:0xbf98e0

    void SetValue(const char* pValue) { m_pConVar->SetValue(pValue); }
    void SetValue(float flValue) { m_pConVar->SetValue(flValue); }
    // public SDK FORCEINLINE_CVAR forms (client.dll:0x209190 "r_grass_quality", 0x209240 "r_dota_normal_maps")
    void SetValue(int nValue) { m_pConVar->SetValue(nValue); }
    void SetValue(bool bValue) { m_pConVar->SetValue(bValue ? 1 : 0); }
    void Init(const char* pName, bool bIgnoreMissing); // src: client.dll:0xbfa2f0
    bool IsValid() const; // src: client.dll:0xbfacb0
    bool GetBool() const { return m_pConVarState->m_Value.m_nValue != 0; } // src: client.dll:0x1fcf85
    const char* GetString() const { return m_pConVarState->m_Value.m_pszString; } // src: client.dll:0x1fd45c
    int GetInt() const { return m_pConVarState->m_Value.m_nValue; } // public SDK; src: client.dll:0x20840a, 0x207dae
    float GetFloat() const { return m_pConVarState->m_Value.m_fValue; }
    const char* GetDefault() const { return m_pConVarState->m_pszDefaultValue; } // public SDK; src: client.dll:0x1fd6c3, 0x20a764

    IConVar* m_pConVar;     // +0x00
    ConVar* m_pConVarState; // +0x08
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");
