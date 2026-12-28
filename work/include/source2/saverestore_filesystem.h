#pragma once
// src: RTTI (.?AVCSaveRestoreFileSystemPassthrough@@, .?AVISaveRestoreFileSystem@@ in client.dll & server.dll)
//      str "MOD" @ 0xd4b648, "SAVE/" @ 0xe4b648, "%s%s" @ 0xd5f9cc, "CL" @ 0xd6d9f4,
//          "%s:  %s WRITE DirectoryClear( %s, %s )\n" @ 0xe4bc78,
//          "%s:  %s WRITE CSaveRestoreFileSystemPassthrough::AsyncWrite( %s : %d bytes )\n" @ 0xe4bf50,
//          "Not using save-in-memory path!\n" @ 0xe4bc58
// Canonical Source 2 CSaveRestoreFileSystemPassthrough header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int32_t V_snprintf(char* pDest, int32_t nDestLen, const char* pFormat, ...);
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int32_t nChannelID, int32_t nSeverity);
__declspec(dllimport) int32_t LoggingSystem_Log(int32_t nChannelID, int32_t nSeverity, const char* pMessageFormat, ...);
__declspec(dllimport) void Msg(const char* pMsg, ...);
}

struct CSrFsUtlString {
    char* m_pString;

    CSrFsUtlString() : m_pString(nullptr) {}
    ~CSrFsUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge(); // src: client.dll:0xaf4d00
};
static_assert(sizeof(CSrFsUtlString) == 0x08, "CSrFsUtlString size");

class ISrFileSystem;

struct CSrFileFindHandle {
    ISrFileSystem* m_pFileSystem; // +0x00
    int64_t m_nHandle;            // +0x08

    CSrFileFindHandle() : m_pFileSystem(nullptr), m_nHandle(0) {}
    ~CSrFileFindHandle();
};
static_assert(sizeof(CSrFileFindHandle) == 0x10, "CSrFileFindHandle size");

class ISrFileSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void RemoveFile(const char* pRelativePath, const char* pPathID);                        // slot 28 (+0xe0)
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41();
    virtual const char* FindNext(CSrFileFindHandle* pHandle);                                       // slot 42 (+0x150)
    virtual void v43();
    virtual void FindClose(CSrFileFindHandle* pHandle);                                             // slot 44 (+0x160)
    virtual const char* FindFirstEx(const char* pWildCard, const char* pPathID, CSrFileFindHandle* pHandle); // slot 45 (+0x168)
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
    virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81();
    virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85();
    virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90();
    virtual int32_t AsyncWrite(const char* pFileName, const void* pSrc, int32_t nSrcBytes,
                               uint32_t nFlags, void* pfnCallback, void* pUserData);                // slot 91 (+0x2d8)
};

inline CSrFileFindHandle::~CSrFileFindHandle() {
    if (m_pFileSystem) {
        m_pFileSystem->FindClose(this);
    }
    m_pFileSystem = nullptr;
    m_nHandle = 0;
}

class ISrWorldSession {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual CSrFsUtlString GetSessionName(); // slot 36 (+0x120)
};

struct CSrSaveRestoreOwner {
    uint8_t m_Opaque00[0x20b8];       // +0x0000..+0x20b8 // RULE-EXCEPTION: filler-member, opaque save-restore owner prefix before m_pSession (+0x20b8)
    ISrWorldSession* m_pWorldSession; // +0x20b8
};
static_assert(offsetof(CSrSaveRestoreOwner, m_pWorldSession) == 0x20b8, "CSrSaveRestoreOwner::m_pWorldSession");

extern CSrSaveRestoreOwner* g_pSrSaveRestoreOwner; // src: client.dll:0x118d6b0
extern ISrFileSystem* g_pSrFullFileSystem;         // src: client.dll:0x111bc20
extern int32_t g_nSrLogChannel;                    // src: client.dll:0x1153a7c

// public Source SDK game/shared/saverestoretypes.h (first four methods; the vtable server.dll:0xef3ad0 has no destructor)
class ISaveRestoreFileSystem {
public:
    virtual void* Open(const char* pFullName, const char* pOptions, const char* pPathID = nullptr) = 0; // slot 0: server.dll:0x736ee0
    virtual void Close(void* hFile) = 0;                                                               // slot 1: server.dll:0x736f10
    virtual int Read(void* pOutput, int nSize, void* hFile) = 0;                                       // slot 2: server.dll:0x736f30
    virtual int Write(const void* pInput, int nSize, void* hFile) = 0;                                 // slot 3: server.dll:0x736f50
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void DirectoryClear(const char* pWildcard, const char* pReason) = 0; // client.dll:0xe51d80 slot 20
};

class CSaveRestoreFileSystemPassthrough : public ISaveRestoreFileSystem {
public:
    void* Open(const char* pFullName, const char* pOptions, const char* pPathID) override;
    void Close(void* hFile) override;
    int Read(void* pOutput, int nSize, void* hFile) override;
    int Write(const void* pInput, int nSize, void* hFile) override;
    int32_t AsyncWrite(const char* pFileName, const void* pSrc, int32_t nSrcBytes,
                       bool bFreeMemory, bool bAppend, void* pfnCallback, void* pUserData);
    void DirectoryClear(const char* pWildcard, const char* pReason) override;
    bool DirectoryExtract(void* pFile, int32_t nFileCount, const char* pReason); // src: server.dll:0x737670
    void AuditFiles();                             // src: server.dll:0x737b50 (slot 21)
    bool LoadFileFromDisk(const char* pFilename); // src: server.dll:0x737b60 (slot 22)
};

extern CSaveRestoreFileSystemPassthrough g_SaveRestoreFileSystem; // client.dll:0x10b2f08
