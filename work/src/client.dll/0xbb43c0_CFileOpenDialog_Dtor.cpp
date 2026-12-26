// src: RTTI (.?AVCFileOpenDialog@panorama@@ in client.dll)
// Reconstructed panorama::CFileOpenDialog::~CFileOpenDialog (client.dll:0xbb43c0, 485 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

extern "C" {
struct IMemAlloc_t {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Free(void* pMem); // slot 5 (+0x28)
};
__declspec(dllimport) extern IMemAlloc_t* g_pMemAlloc;
}

namespace panorama {

struct FileDialogUtlMemory {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~FileDialogUtlMemory() { Purge(); }
};

struct FileDialogUtlVector {
    int32_t m_Size;
    FileDialogUtlMemory m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~FileDialogUtlVector() { Purge(); }
};

struct FileDialogEntryVector {
    int32_t m_Size;
    FileDialogUtlMemory m_Memory;

    void PurgeAndDestroy(); // src: client.dll:0xbb9430
    ~FileDialogEntryVector() {
        PurgeAndDestroy();
        m_Memory.Purge();
    }
};

struct FileDialogUtlString {
    char* m_pString;

    void Purge(); // src: client.dll:0xaf4d00
    ~FileDialogUtlString() {
        if (m_pString) {
            Purge();
        }
    }
};

struct FileDialogBlock {
    void* m_pSlots[8];
};

class CPanel2D {
public:
    virtual ~CPanel2D(); // src: client.dll:0xaf5df0
    void* m_pPanel;   // +0x08
    void* m_pField10; // +0x10
    void* m_pField18; // +0x18
};

class CFileOpenDialog : public CPanel2D {
public:
    ~CFileOpenDialog() override;

    FileDialogBlock m_blk20;          // +0x20..+0x5f
    FileDialogUtlVector m_vec60;      // +0x60..+0x77
    FileDialogBlock m_blk78;          // +0x78..+0xb7
    FileDialogBlock m_blkB8[15];      // +0xb8..+0x477
    void* m_pField478;                // +0x478
    void* m_pField480;                // +0x480
    void* m_pField488;                // +0x488
    FileDialogEntryVector m_vec490;   // +0x490..+0x4a7
    FileDialogUtlVector m_vec4A8;     // +0x4a8..+0x4bf
    FileDialogUtlVector m_vec4C0;     // +0x4c0..+0x4d7
    FileDialogUtlString m_str4D8;     // +0x4d8
};
static_assert(sizeof(CFileOpenDialog) == 0x4e0, "CFileOpenDialog size");

// client.dll:0xbb43c0 (485 B)
CFileOpenDialog::~CFileOpenDialog() {
}

} // namespace panorama
