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
#include "../../include/source2/tier1/convar.h"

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
