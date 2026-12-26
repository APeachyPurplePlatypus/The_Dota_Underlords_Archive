// src: Source SDK tier1/expressioncalculator.cpp / KeyValues.cpp (DefaultConditionalSymbolProc, verified against server.dll:0xbfda30)
#include <stdint.h>

class IKeyValuesSystem {
public:
    virtual void RegisterSizeofKeyValues(int size) = 0;
    virtual void *AllocKeyValuesMemory(int size) = 0;
    virtual void FreeKeyValuesMemory(void *pMem) = 0;
    virtual int GetSymbolForString(const char *name, bool bCreate = true) = 0;
    virtual const char *GetStringForSymbol(int symbol) = 0;
    virtual void AddKeyValuesToMemoryLeakList(void *pMem, int name) = 0;
    virtual void RemoveKeyValuesFromMemoryLeakList(void *pMem) = 0;
    virtual void SetKeyValuesExpressionSymbol(const char *name, bool bValue) = 0;
    virtual bool GetKeyValuesExpressionSymbol(const char *name) = 0;
};

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char *s1, const char *s2);
__declspec(dllimport) int Plat_GetOSType();
__declspec(dllimport) bool Plat_IsHighDPI();
__declspec(dllimport) IKeyValuesSystem *KeyValuesSystem();
}

bool DefaultConditionalSymbolProc(const char *pKey) {
    if (*pKey == '$') {
        pKey++;
    }
    if (!V_stricmp_fast(pKey, "WIN32")) {
        return true;
    }
    if (!V_stricmp_fast(pKey, "WINDOWS")) {
        return true;
    }
    if (!V_stricmp_fast(pKey, "X360")) {
        return false;
    }
    if (!V_stricmp_fast(pKey, "PS3")) {
        return false;
    }
    if (!V_stricmp_fast(pKey, "OSX")) {
        return false;
    }
    if (!V_stricmp_fast(pKey, "LINUX")) {
        return false;
    }
    if (!V_stricmp_fast(pKey, "POSIX")) {
        return false;
    }
    if (!V_stricmp_fast(pKey, "WINXP")) {
        return Plat_GetOSType() == 7;
    }
    if (!V_stricmp_fast(pKey, "GAMECONSOLE")) {
        return false;
    }
    if (!V_stricmp_fast(pKey, "DEMO")) {
        return false;
    }
    V_stricmp_fast(pKey, "LOWVIOLENCE");
    if (!V_stricmp_fast(pKey, "HIGHDPI")) {
        return Plat_IsHighDPI();
    }
    return KeyValuesSystem()->GetKeyValuesExpressionSymbol(pKey);
}
