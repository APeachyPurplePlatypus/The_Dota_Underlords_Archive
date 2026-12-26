// Source 2 tier1 console variable initialization and shutdown TU (tier1/convar.cpp).
// src: RTTI ConVar (client.dll:0xcef900/0xcef9b8, server.dll:0xc7b688/0xc7b740)
// src: str "%i %i %i %i" & "ConVar(%s) defined with infinite float value (%s)\n"
//      (client.dll:0xbf9ec0, server.dll:0xbdb760; ConVar_Unregister: client.dll:0xbf9e60, server.dll:0xbdb700)

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <float.h>

extern "C" {
// src: export tier0.dll!V_sscanf, V_atof, V_atoi, Warning
__declspec(dllimport) int V_sscanf(const char* buffer, const char* format, ...);
__declspec(dllimport) double V_atof(const char* str);
__declspec(dllimport) int V_atoi(const char* str);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

typedef void (*FnChangeCallback_t)(void* var, const char* pOldValue, float flOldValue);

// src: RTTI CUtlVector<FnChangeCallback_t> (client.dll:0x0b97f0 AddToTail)
template <class T>
class CUtlVector {
public:
    int m_Size;             // 0x00, src: tier1/utlvector.h
    T* m_pMemory;           // 0x08, src: tier1/utlmemory.h
    int m_nAllocationCount; // 0x10, src: tier1/utlmemory.h
    int m_nGrowSize;        // 0x14, src: tier1/utlmemory.h
    int AddToTail(const T& src);
};

// src: client.dll:0x104ea68 / 0x104ea70 (.data empty string pointers)
static const char* s_pEmptyString = "";
static const char* s_pDefaultEmptyString = "";

// src: client.dll:0x112d638 / 0x112d640 (.data global ConCommandBase list & accessor)
extern class ConCommandBase* g_pConCommandList;
extern void* g_pConCommandRegistry;

// src: client.dll:0x111bb48 / 0x112d768 / 0x104ea60 (ICvar* g_pCVar, s_bRegistered, s_nCVarFlag)
class ICvar {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void UnregisterConCommands(int id); // +0x70, src: client.dll:0xbf9e98
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void UnregisterConCommandBase(int id); // +0x118, src: client.dll:0xbf9e82
};

extern ICvar* g_pCVar;
extern bool g_bConVarRegistered;
extern int g_nCVarDLLIdentifier;

// src: RTTI ConCommandBase (client.dll:0xcef878 / 0xcef900)
class ConCommandBase {
public:
    virtual ~ConCommandBase();
    virtual bool IsCommand() const;
    virtual bool IsFlagSet(uint64_t flag) const;
    virtual void AddFlags(uint64_t flags);
    virtual void RemoveFlags(uint64_t flags);
    virtual uint64_t GetFlags() const;
    virtual const char* GetName() const;
    virtual const char* GetHelpText() const;
    virtual bool IsRegistered() const;
    virtual int GetDLLIdentifier() const;
    virtual void CreateBase(const char* pName, const char* pHelpString = 0, uint64_t flags = 0);
    virtual void Init();
    virtual void Register(); // +0x60, src: client.dll:0xbfa09a

    inline void CreateBaseImpl(const char* pName, const char* pHelpString, uint64_t flags) {
        m_bRegistered = false;
        m_pszName = pName;
        m_pszHelpString = pHelpString ? pHelpString : s_pEmptyString;
        m_nFlags = flags;
        if (!(flags & 1)) {
            m_pNext = g_pConCommandList;
            g_pConCommandList = this;
        } else {
            m_pNext = nullptr;
        }
        if (g_pConCommandRegistry)
            Register();
    }

    ConCommandBase* m_pNext;     // 0x08, src: client.dll:0xbfa075
    bool m_bRegistered;          // 0x10, src: client.dll:0xbfa054
    bool m_bUnk11;               // 0x11, src: client.dll:0xbf9652
    const char* m_pszName;       // 0x18, src: client.dll:0xbfa05c
    const char* m_pszHelpString; // 0x20, src: client.dll:0xbfa060
    uint64_t m_nFlags;           // 0x28, src: client.dll:0xbfa064
};
static_assert(sizeof(ConCommandBase) == 0x30, "ConCommandBase size");

// src: RTTI IConVar (secondary vptr at ConVar+0x30, client.dll:0xcef9b8)
class IConVar {
public:
    virtual void SetValue(const char* pValue) = 0;
};

// src: RTTI ConVar (client.dll:0xcef900 / 0xcef9b8)
class ConVar : public ConCommandBase, public IConVar {
public:
    void Create(const char* pName, const char* pDefaultValue, uint64_t flags,
                const char* pHelpString, bool bMin, float fMin,
                bool bMax, float fMax, FnChangeCallback_t callback);

    ConVar* m_pParent;                                   // 0x38, src: client.dll:0xbf9ee4
    const char* m_pszDefaultValue;                       // 0x40, src: client.dll:0xbf9f1f
    char* m_pszString;                                   // 0x48, src: client.dll:0xbf9f61
    int m_StringLength;                                  // 0x50, src: client.dll:0xbf9f4e
    float m_fValue;                                      // 0x54, src: client.dll:0xbf9fea
    union {
        int m_nValue;                                    // 0x58, src: client.dll:0xbfa042
        uint8_t m_rgba[4];                               // 0x58, src: client.dll:0xbf9fc9
    };
    int m_nColorPad;                                     // 0x5c, src: guess: alignment before m_fMinVal
    float m_fMinVal;                                     // 0x60, src: client.dll:0xbf9ef9
    float m_fMaxVal;                                     // 0x64, src: client.dll:0xbf9f17
    bool m_bHasMin;                                      // 0x68, src: client.dll:0xbf9f0c
    bool m_bHasMax;                                      // 0x69, src: client.dll:0xbf9f1c
    CUtlVector<FnChangeCallback_t> m_fnChangeCallbacks;  // 0x70, src: client.dll:0xbf9f25
};
static_assert(sizeof(ConVar) == 0x88, "ConVar size");

static inline bool IsFiniteFloat(float f) {
    uint32_t bits = *(const uint32_t*)&f;
    return (bits & 0x7f800000u) != 0x7f800000u;
}

// src: client.dll:0xbf9e60, server.dll:0xbdb700 (81 B)
void ConVar_Unregister() {
    if (!g_pCVar || !g_bConVarRegistered)
        return;
    g_pCVar->UnregisterConCommandBase(g_nCVarDLLIdentifier);
    g_pCVar->UnregisterConCommands(g_nCVarDLLIdentifier);
    g_nCVarDLLIdentifier = -1;
    g_bConVarRegistered = false;
}

// src: client.dll:0xbf9ec0, server.dll:0xbdb760 (493 B)
void ConVar::Create(const char* pName, const char* pDefaultValue, uint64_t flags,
                    const char* pHelpString, bool bMin, float fMin,
                    bool bMax, float fMax, FnChangeCallback_t callback)
{
    m_pParent = this;
    m_pszDefaultValue = pDefaultValue ? pDefaultValue : s_pDefaultEmptyString;
    m_bHasMin = bMin;
    m_fMinVal = fMin;
    m_bHasMax = bMax;
    m_fMaxVal = fMax;

    if (callback) {
        m_fnChangeCallbacks.AddToTail(callback);
    }

    m_StringLength = (int)strlen(m_pszDefaultValue) + 1;
    m_pszString = new char[m_StringLength];
    memcpy(m_pszString, m_pszDefaultValue, m_StringLength);

    int rgba[4];
    int nParsed = V_sscanf(m_pszString, "%i %i %i %i", &rgba[0], &rgba[1], &rgba[2], &rgba[3]);
    if (nParsed >= 3) {
        if (nParsed == 3)
            rgba[3] = 255;
        if ((unsigned int)rgba[0] <= 255 && (unsigned int)rgba[1] <= 255 &&
            (unsigned int)rgba[2] <= 255 && (unsigned int)rgba[3] <= 255) {
            m_rgba[0] = (uint8_t)rgba[0];
            m_rgba[1] = (uint8_t)rgba[1];
            m_rgba[2] = (uint8_t)rgba[2];
            m_rgba[3] = (uint8_t)rgba[3];
            m_fValue = (float)m_nValue;
            goto finish;
        }
    }
    m_fValue = (float)V_atof(m_pszString);
    if (!IsFiniteFloat(m_fValue)) {
        Warning("ConVar(%s) defined with infinite float value (%s)\n", pName, m_pszString);
        m_fValue = FLT_MAX;
    }
    m_nValue = V_atoi(m_pszString);

finish:
    CreateBaseImpl(pName, pHelpString, flags);
}
