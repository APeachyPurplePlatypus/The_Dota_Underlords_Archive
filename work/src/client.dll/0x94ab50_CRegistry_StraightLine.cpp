// src: RTTI (.?AVCRegistry@@ in client.dll, vtable 0xebef60; str "Software\Valve\%s" @ 0xebed60,
//      str "%s\Settings" @ 0xebed50)
// Reconstructed Source 2 CRegistry Windows Registry methods (6 RVAs):
//   ReadInt (0x94ae80, 84 B), WriteInt (0x94aee0, 57 B),
//   ReadString (0x94af20, 102 B), WriteString (0x94af90, 62 B),
//   DirectInit (0x94afd0, 132 B), Init (0x94b060, 56 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/tier0_memalloc.h"

typedef void* HKEY_t;
typedef uint32_t DWORD_t;
typedef int32_t LONG_t;

extern "C" {
__declspec(dllimport) int wsprintfA(char* lpOut, const char* lpFmt, ...);
__declspec(dllimport) LONG_t RegCreateKeyExA(
    HKEY_t hKey, const char* lpSubKey, DWORD_t Reserved, char* lpClass,
    DWORD_t dwOptions, DWORD_t samDesired, void* lpSecurityAttributes,
    HKEY_t* phkResult, DWORD_t* lpdwDisposition);
__declspec(dllimport) LONG_t RegQueryValueExA(
    HKEY_t hKey, const char* lpValueName, DWORD_t* lpReserved,
    DWORD_t* lpType, uint8_t* lpData, DWORD_t* lpcbData);
__declspec(dllimport) LONG_t RegSetValueExA(
    HKEY_t hKey, const char* lpValueName, DWORD_t Reserved,
    DWORD_t dwType, const uint8_t* lpData, DWORD_t cbData);
}

static const DWORD_t kRegSz = 1;
static const DWORD_t kRegDword = 4;
static const DWORD_t kKeyAllAccess = 0xF003Fu;
static const uintptr_t kHKeyCurrentUser = static_cast<uintptr_t>(0xFFFFFFFF80000001ULL);

class IRegistry {
public:
    virtual ~IRegistry() {}                                                                     // slot 0 (+0x00)
    virtual bool Init(const char* platformName) = 0;                                            // slot 1 (+0x08)
    virtual void Shutdown() = 0;                                                                // slot 2 (+0x10)
    virtual int ReadInt(const char* key, int defaultValue) = 0;                                 // slot 4 (+0x20)
    virtual int ReadInt(const char* pKeyBase, const char* pKey, int defaultValue) = 0;          // slot 3 (+0x18)
    virtual void WriteInt(const char* key, int value) = 0;                                      // slot 6 (+0x30)
    virtual void WriteInt(const char* pKeyBase, const char* pKey, int value) = 0;               // slot 5 (+0x28)
    virtual const char* ReadString(const char* key, const char* defaultValue) = 0;              // slot 8 (+0x40)
    virtual const char* ReadString(const char* pKeyBase, const char* pKey, const char* def) = 0;// slot 7 (+0x38)
    virtual void WriteString(const char* key, const char* value) = 0;                           // slot 10 (+0x50)
    virtual void WriteString(const char* pKeyBase, const char* pKey, const char* value) = 0;    // slot 9 (+0x48)
    virtual bool DirectInit(const char* subkey) = 0;                                            // slot 11 (+0x58)
};

class CRegistry : public IRegistry {
public:
    virtual ~CRegistry() override {}
    virtual bool Init(const char* platformName) override;
    virtual void Shutdown() override;
    virtual int ReadInt(const char* key, int defaultValue) override;
    virtual int ReadInt(const char* pKeyBase, const char* pKey, int defaultValue) override;
    virtual void WriteInt(const char* key, int value) override;
    virtual void WriteInt(const char* pKeyBase, const char* pKey, int value) override;
    virtual const char* ReadString(const char* key, const char* defaultValue) override;
    virtual const char* ReadString(const char* pKeyBase, const char* pKey, const char* def) override;
    virtual void WriteString(const char* key, const char* value) override;
    virtual void WriteString(const char* pKeyBase, const char* pKey, const char* value) override;
    virtual bool DirectInit(const char* subkey) override;

    bool m_bValid;   // +0x08
    HKEY_t m_hKey;   // +0x10
};
static_assert(offsetof(CRegistry, m_bValid) == 0x08, "CRegistry::m_bValid offset");
static_assert(offsetof(CRegistry, m_hKey) == 0x10, "CRegistry::m_hKey offset");
static_assert(sizeof(CRegistry) == 0x18, "CRegistry size");

// client.dll:0x94ae80 (84 B)
int CRegistry::ReadInt(const char* key, int defaultValue) {
    if (!m_bValid) {
        return defaultValue;
    }
    DWORD_t dwType;
    DWORD_t dwSize = sizeof(DWORD_t);
    int nValue;
    LONG_t lResult = RegQueryValueExA(
        m_hKey, key, nullptr, &dwType, reinterpret_cast<uint8_t*>(&nValue), &dwSize);
    if (lResult == 0 && dwType == kRegDword) {
        return nValue;
    }
    return defaultValue;
}

// client.dll:0x94aee0 (57 B)
void CRegistry::WriteInt(const char* key, int value) {
    if (!m_bValid) {
        return;
    }
    RegSetValueExA(
        m_hKey, key, 0, kRegDword, reinterpret_cast<const uint8_t*>(&value), sizeof(DWORD_t));
}

// client.dll:0x94af20 (102 B)
const char* CRegistry::ReadString(const char* key, const char* defaultValue) {
    static char s_szString[512];
    s_szString[0] = '\0';
    DWORD_t dwSize = sizeof(s_szString);
    if (!m_bValid) {
        return defaultValue;
    }
    DWORD_t dwType;
    LONG_t lResult = RegQueryValueExA(
        m_hKey, key, nullptr, &dwType, reinterpret_cast<uint8_t*>(s_szString), &dwSize);
    if (lResult == 0 && dwType == kRegSz) {
        return s_szString;
    }
    return defaultValue;
}

// client.dll:0x94af90 (62 B)
void CRegistry::WriteString(const char* key, const char* value) {
    if (!m_bValid) {
        return;
    }
    DWORD_t dwSize = static_cast<DWORD_t>(strlen(value) + 1);
    RegSetValueExA(
        m_hKey, key, 0, kRegSz, reinterpret_cast<const uint8_t*>(value), dwSize);
}

// client.dll:0x94afd0 (132 B)
bool CRegistry::DirectInit(const char* subkey) {
    char szKey[1024];
    wsprintfA(szKey, "Software\\Valve\\%s", subkey);
    DWORD_t dwDisposition;
    LONG_t lResult = RegCreateKeyExA(
        reinterpret_cast<HKEY_t>(kHKeyCurrentUser),
        szKey,
        0,
        nullptr,
        0,
        kKeyAllAccess,
        nullptr,
        &m_hKey,
        &dwDisposition);
    if (lResult != 0) {
        m_bValid = false;
        return false;
    }
    m_bValid = true;
    return true;
}

// client.dll:0x94b060 (56 B)
bool CRegistry::Init(const char* platformName) {
    char szSubKey[512];
    wsprintfA(szSubKey, "%s\\Settings", platformName);
    return DirectInit(szSubKey);
}
