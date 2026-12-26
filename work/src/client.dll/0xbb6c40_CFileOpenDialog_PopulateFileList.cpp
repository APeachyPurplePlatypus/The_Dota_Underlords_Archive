// src: guess - CFileOpenDialog::PopulateFileList (client.dll:0xbb6c40, 891 B).
//      uses RTTI .?AVCFileOpenDialogEntry@panorama@@ (vtable client.dll:0xcdcea0, sizeof 0x80),
//      str "FileRow", str "item", imp:tier0.dll!V_stristr_fast, KeyValues (0xbfc8e0 / 0xbfc780 / 0xc05a60),
//      and existing layout from 0xbb45f0_CFileOpenDialogEntry_Dtor.cpp.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/panorama/button.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlvector.h"

__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z

namespace panorama {

extern bool MatchFileFilterPattern(const char* pchText, const char* pchPattern); // src: client.dll:0xbb6830
extern CPanoramaSymbol g_EventType_FileRowActivated;                             // src: client.dll:0x104c108

struct FileDialogString {
    char* m_pString; // +0x00

    FileDialogString() : m_pString(nullptr) {}
    FileDialogString& operator=(const FileDialogString& rhs); // src: client.dll:0xbf6490

    const char* Get() const { return m_pString ? m_pString : ""; }
    int32_t Length() const { return m_pString ? (int32_t)strlen(m_pString) : 0; }
};
static_assert(sizeof(FileDialogString) == 8, "FileDialogString size");

struct FileEntryData {
    FileDialogString m_strName;    // +0x00
    FileDialogString m_strPath;    // +0x08
    uint64_t m_nField10;           // +0x10
    FileDialogString m_strDisplay; // +0x18
    FileDialogString m_strSize;    // +0x20
    uint64_t m_nField28;           // +0x28
    uint64_t m_nField30;           // +0x30
    FileDialogString m_strExt;     // +0x38
    FileDialogString m_strDate;    // +0x40
    FileDialogString m_strType;    // +0x48
    bool m_bIsDirectory;           // +0x50
};
static_assert(sizeof(FileEntryData) == 0x58, "FileEntryData size");
static_assert(offsetof(FileEntryData, m_strExt) == 0x38, "m_strExt");
static_assert(offsetof(FileEntryData, m_bIsDirectory) == 0x50, "m_bIsDirectory");

class FileDialogKeyValues {
public:
    static void* operator new(size_t nSize);        // src: client.dll:0xbfc8e0
    explicit FileDialogKeyValues(const char* name); // src: client.dll:0xbfc780
    void deleteThis();                              // src: client.dll:0xc05a60

    uint8_t m_Opaque[0x14]; // RULE-EXCEPTION: filler-member, opaque KeyValues storage (sizeof 0x14)
};
static_assert(sizeof(FileDialogKeyValues) == 0x14, "FileDialogKeyValues size");

// src: RTTI .?AVCFileOpenDialogEntry@panorama@@ (vtable client.dll:0xcdcea0, sizeof 0x80)
class CFileOpenDialogEntry : public CButton {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CFileOpenDialogEntry(CPanel2D* pParent, const char* pchID)
        : CButton(pParent, pchID) {
        m_pPanel->AddClass("FileRow");
        m_bFlag78 = false;
        if (g_pUIEngine) {
            g_pUIEngine->RegisterEventHandler(
                g_EventType_FileRowActivated,
                static_cast<IUIPanelClient*>(this),
                UtlMakeDelegate(this, &CFileOpenDialogEntry::OnActivated));
        }
    }

    ~CFileOpenDialogEntry() override;
    bool OnActivated(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xbb8ad0

    void SetEntryData(const FileEntryData& data) {
        m_data = data;
    }

    FileEntryData m_data; // +0x20..+0x78
    bool m_bFlag78;       // +0x78
};
static_assert(sizeof(CFileOpenDialogEntry) == 0x80, "CFileOpenDialogEntry size");
static_assert(offsetof(CFileOpenDialogEntry, m_bFlag78) == 0x78, "m_bFlag78");

class CFileOpenDialog : public CPanel2D {
public:
    void PopulateFileList();  // client.dll:0xbb6c40 (891 B)
    void UpdateListLayout();  // src: client.dll:0xbb9600

    void* m_pField20;                                  // +0x20
    CPanel2D* m_pFileListPanel;                        // +0x28
    uint8_t m_OpaqueHead[0x458];                       // +0x30..+0x488 // RULE-EXCEPTION: filler-member, opaque CFileOpenDialog state
    int32_t m_nFilterMode;                             // +0x488
    uint32_t m_nPad48c;                                // +0x48c
    CUtlVector<FileEntryData> m_vecEntries;            // +0x490
    CUtlVector<FileEntryData*> m_vecFilteredEntries;   // +0x4a8
    int32_t m_nSelectedIndex;                          // +0x4c0
    uint8_t m_OpaqueMid[0x14];                         // +0x4c4..+0x4d8 // RULE-EXCEPTION: filler-member, opaque CFileOpenDialog state
    FileDialogString m_strFilter;                      // +0x4d8
};
static_assert(offsetof(CFileOpenDialog, m_pFileListPanel) == 0x28, "m_pFileListPanel");
static_assert(offsetof(CFileOpenDialog, m_nFilterMode) == 0x488, "m_nFilterMode");
static_assert(offsetof(CFileOpenDialog, m_vecEntries) == 0x490, "m_vecEntries");
static_assert(offsetof(CFileOpenDialog, m_vecFilteredEntries) == 0x4a8, "m_vecFilteredEntries");
static_assert(offsetof(CFileOpenDialog, m_nSelectedIndex) == 0x4c0, "m_nSelectedIndex");
static_assert(offsetof(CFileOpenDialog, m_strFilter) == 0x4d8, "m_strFilter");

// client.dll:0xbb6c40 (891 B)
void CFileOpenDialog::PopulateFileList() {
    m_vecFilteredEntries.RemoveAll();

    for (int i = 0; i < m_vecEntries.Count(); ++i) {
        FileEntryData& entry = m_vecEntries[i];
        if (!entry.m_bIsDirectory && m_nFilterMode != 0 && m_strFilter.Length() > 0) {
            if (!V_stristr_fast(entry.m_strExt.Get(), m_strFilter.Get()) &&
                !MatchFileFilterPattern(entry.m_strExt.Get(), m_strFilter.Get())) {
                continue;
            }
        }
        m_vecFilteredEntries.AddToTail(&m_vecEntries[i]);
    }

    m_pFileListPanel->m_pPanel->RemoveAndDeleteChildren();
    m_nSelectedIndex = 0;

    FileDialogKeyValues* pKV = new FileDialogKeyValues("item");
    for (int i = 0; i < m_vecFilteredEntries.Count(); ++i) {
        FileEntryData* pEntry = m_vecFilteredEntries[i];
        CFileOpenDialogEntry* pRow = new CFileOpenDialogEntry(m_pFileListPanel, nullptr);
        pRow->SetEntryData(*pEntry);
    }

    pKV->deleteThis();
    UpdateListLayout();
}

} // namespace panorama
