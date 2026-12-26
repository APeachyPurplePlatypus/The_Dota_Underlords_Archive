// src: RTTI (.?AVCFileOpenDialogEntry@panorama@@, vtable client.dll:0xcdcea0, dtor client.dll:0xbb45f0, 187 B);
//      uses canonical source2/panorama/button.h.
// guess: member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/button.h"

namespace panorama {

extern void FreeUtlStringBuffer(void** ppData); // src: client.dll:0xaf4d00

struct CDialogUtlString {
    ~CDialogUtlString() {
        if (m_pData) {
            FreeUtlStringBuffer(&m_pData);
        }
    }
    void* m_pData;
};

struct FileEntryStrings {
    CDialogUtlString m_strName;       // +0x00 (+0x20)
    CDialogUtlString m_strPath;       // +0x08 (+0x28)
    uint64_t m_nUnk30;                // +0x10 (+0x30)
    CDialogUtlString m_strExt;        // +0x18 (+0x38)
    CDialogUtlString m_strSize;       // +0x20 (+0x40)
    uint64_t m_nUnk48;                // +0x28 (+0x48)
    uint64_t m_nUnk50;                // +0x30 (+0x50)
    CDialogUtlString m_strDate;       // +0x38 (+0x58)
    CDialogUtlString m_strType;       // +0x40 (+0x60)
    CDialogUtlString m_strSortKey;    // +0x48 (+0x68)
};

class CFileOpenDialogEntry : public CButton {
public:
    CFileOpenDialogEntry(CPanel2D* pParent, const char* pchID) : CButton(pParent, pchID) {}
    ~CFileOpenDialogEntry() override {}

    static void* operator new(size_t nSize);

    FileEntryStrings m_data;          // +0x20..+0x70
    uint64_t m_nUnk70;                // +0x70
    uint64_t m_nUnk78;                // +0x78
};
static_assert(offsetof(CFileOpenDialogEntry, m_data) == 0x20, "m_data");
static_assert(offsetof(CFileOpenDialogEntry, m_data.m_strName) == 0x20, "m_strName");
static_assert(offsetof(CFileOpenDialogEntry, m_data.m_strSortKey) == 0x68, "m_strSortKey");
static_assert(sizeof(CFileOpenDialogEntry) == 0x80, "CFileOpenDialogEntry size");

CFileOpenDialogEntry* CreateFileOpenDialogEntry(CPanel2D* pParent, const char* pchID) {
    return new CFileOpenDialogEntry(pParent, pchID);
}

} // namespace panorama
