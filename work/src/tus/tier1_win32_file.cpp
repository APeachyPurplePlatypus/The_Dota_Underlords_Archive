// tier1/win32_file.cpp - CWin32Filename path conversion pool and OpenWin32File wrapper.
// src: str "\\\\?\\UNC\\", str "\\\\?\\"; imp:tier0.dll!_V_MakeAbsolutePath, V_FixDoubleSlashes, V_UTF8ToUTF16;
//      imp:KERNEL32.dll!CreateFileW, GetLastError, SetFileTime;
//      client.dll:0xc131e0 (AllocWin32FilenameBuffer, 157 B), 0xc12ab0 (CWin32Filename::CWin32Filename, 447 B),
//      0xc12c90 (OpenWin32File, 1060 B, 4 ch).
// Recipe: tier1 area, toolset 14.29.30148 valve /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define TIER0_TSLIST_INLINE_OPS
#include "source2/tier0_tslist_g13.h"

extern "C" {
__declspec(dllimport) void _V_MakeAbsolutePath(char* pOut, int outLen, const char* pPath, const char* pStartingDir, bool bLowercaseName); // src: imp:tier0.dll!_V_MakeAbsolutePath
__declspec(dllimport) void V_FixDoubleSlashes(char* pStr);                                                                                  // src: imp:tier0.dll!V_FixDoubleSlashes
__declspec(dllimport) int V_UTF8ToUTF16(const char* pUTF8, wchar_t* pwchDest, int cubDestSizeInBytes, int ePolicy);                         // src: imp:tier0.dll!V_UTF8ToUTF16
}

typedef void* HANDLE;
typedef uint32_t DWORD;
typedef int BOOL;

struct FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateFileW(
    const wchar_t* lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
    void* lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile); // src: imp:KERNEL32.dll!CreateFileW
__declspec(dllimport) DWORD __stdcall GetLastError();  // src: imp:KERNEL32.dll!GetLastError
__declspec(dllimport) BOOL __stdcall SetFileTime(
    HANDLE hFile, const FILETIME* lpCreationTime, const FILETIME* lpLastAccessTime, const FILETIME* lpLastWriteTime); // src: imp:KERNEL32.dll!SetFileTime
}

extern alignas(16) CTSListBase g_Win32FilenamePool; // src: client.dll:0x112d8a0; guess: name

// src: client.dll:0xc131e0 (157 B); guess: function name
void* AllocWin32FilenameBuffer() {
    TSLNodeBase_t* pNode = g_Win32FilenamePool.Pop();
    if (pNode) {
        return pNode;
    }
    return ::operator new(0x20000);
}

// src: client.dll:0xc12ab0, 0xc12c90; guess: class and member names
class CWin32Filename {
public:
    explicit CWin32Filename(const char* pFilename);
    ~CWin32Filename() {
        if (m_pWide) {
            g_Win32FilenamePool.Push(reinterpret_cast<TSLNodeBase_t*>(m_pWide));
        }
        if (m_pNarrow) {
            g_Win32FilenamePool.Push(reinterpret_cast<TSLNodeBase_t*>(m_pNarrow));
        }
    }

    const wchar_t* AsWide() {
        if (!m_pWide && m_pNarrow[0] != '\0') {
            if (m_pNarrow[0] == '\\' && m_pNarrow[1] == '\\') {
                m_pWide = static_cast<wchar_t*>(AllocWin32FilenameBuffer());
                memcpy(m_pWide, L"\\\\?\\UNC\\", 16);
                V_UTF8ToUTF16(m_pNarrow + 2, m_pWide + 8, 0x1ffec, 4);
                m_pWide[0xfffd] = L'\0';
            } else {
                m_pWide = static_cast<wchar_t*>(AllocWin32FilenameBuffer());
                memcpy(m_pWide, L"\\\\?\\", 8);
                V_UTF8ToUTF16(m_pNarrow, m_pWide + 4, 0x1fff4, 4);
                m_pWide[0xfffd] = L'\0';
            }
        }
        return m_pWide;
    }

    char* m_pNarrow;  // +0x00
    wchar_t* m_pWide; // +0x08
};

// src: client.dll:0xc12ab0 (447 B)
CWin32Filename::CWin32Filename(const char* pFilename)
    : m_pNarrow(nullptr), m_pWide(nullptr) {
    char* pBuf = static_cast<char*>(AllocWin32FilenameBuffer());
    m_pNarrow = pBuf;
    pBuf[0] = '\0';
    if (m_pWide) {
        g_Win32FilenamePool.Push(reinterpret_cast<TSLNodeBase_t*>(m_pWide));
    }
    m_pWide = nullptr;
    _V_MakeAbsolutePath(m_pNarrow, 0x1fffc, pFilename, nullptr, false);
    V_FixDoubleSlashes(m_pNarrow);
}

// src: client.dll:0xc12c90 (1060 B, 4 ch); guess: function name
DWORD OpenWin32File(const char* pFilename, int nAccess, int nShare, int nCreation, uint32_t nFlags, HANDLE* pOutHandle) {
    CWin32Filename winName(pFilename);
    *pOutHandle = reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1));

    DWORD dwAccess;
    switch (nAccess) {
        case 1: dwAccess = 0x80000000u; break;
        case 2: dwAccess = 0x40000000u; break;
        case 3: dwAccess = 0xc0000000u; break;
        default: return 87;
    }

    DWORD dwShare;
    switch (nShare) {
        case 0: dwShare = 0; break;
        case 1: dwShare = 1; break;
        case 2: dwShare = 2; break;
        case 3: dwShare = 3; break;
        case 4: dwShare = 4; break;
        case 5: dwShare = 5; break;
        case 6: dwShare = 6; break;
        case 7: dwShare = 7; break;
        default: return 87;
    }

    DWORD dwCreation;
    switch (nCreation) {
        case 0: dwCreation = 3; break;
        case 1: dwCreation = 4; break;
        case 2: dwCreation = 1; break;
        case 3: dwCreation = 2; break;
        default: return 87;
    }

    DWORD dwFlags = 0x80u;
    if (nFlags & 1) {
        dwFlags |= 0x40000000u;
    }
    if (nFlags & 2) {
        dwFlags |= 0x20000000u;
    }
    if (nFlags & 8) {
        dwFlags |= 0x08000000u;
    }
    if (nFlags & 0x10) {
        dwFlags &= ~0x80u;
        dwFlags |= 0x100u;
    }
    if (nFlags & 0x20) {
        dwFlags |= 0x04000000u;
    }

    HANDLE hFile = CreateFileW(winName.AsWide(), dwAccess, dwShare, nullptr, dwCreation, dwFlags, nullptr);
    *pOutHandle = hFile;
    if (hFile == reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1))) {
        return GetLastError();
    }
    if (nFlags & 4) {
        FILETIME ft;
        ft.dwLowDateTime = 0xffffffffu;
        ft.dwHighDateTime = 0xffffffffu;
        SetFileTime(hFile, nullptr, &ft, nullptr);
    }
    return 0;
}
