// src: client.dll:0xbb9510 (230 B), calls client.dll:0xbb97a0 (CDirectoryPicker::NormalizeAndSelectPath),
//      client.dll:0xbf6550 (CUtlString::Set), client.dll:0xbb8cc0; imp:tier0.dll!_V_strncpy.
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy

struct DirHistoryString {
    char* m_pData;
    void Set(const char* pszValue); // src: client.dll:0xbf6550
};

// src: client.dll:0xbb95b2..0xbb95cd (24-byte CUtlMap/RBTree node: 16-byte links/key + CUtlString value at +0x10)
struct DirHistoryEntry_t {
    int16_t m_nLeft;              // +0x00
    int16_t m_nRight;             // +0x02
    int16_t m_nParent;            // +0x04
    int16_t m_nTag;               // +0x06
    uint64_t m_nKey;              // +0x08
    DirHistoryString m_sPath;     // +0x10
};
static_assert(sizeof(DirHistoryEntry_t) == 24, "DirHistoryEntry_t size");
static_assert(offsetof(DirHistoryEntry_t, m_sPath) == 0x10, "m_sPath offset");

extern DirHistoryEntry_t* g_pDirHistoryEntries; // src: client.dll:0x104dd78

namespace panorama {

class IUIPanelClient;
class CDropDown;

struct IDirPickerItem {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void SetVisible(bool bVisible); // +0x220
};

class CDirectoryPicker {
public:
    virtual void v000();

    IUIPanelClient* m_pSelfPanel;           // +0x08
    uint64_t m_pLayoutNode;                 // +0x10
    uint64_t m_pContextPanel;               // +0x18
    CDropDown* m_pDropDown;                 // +0x20
    uint64_t m_pParentScroll;               // +0x28
    uint64_t m_pBackButton;                 // +0x30
    uint64_t m_pUpButton;                   // +0x38
    uint64_t m_pCreateDirButton;            // +0x40
    uint64_t m_pPathEntry;                  // +0x48
    uint64_t m_pFileList;                   // +0x50
    uint64_t m_pFilterDropDown;             // +0x58
    uint64_t m_pPreviewPanel;               // +0x60
    uint64_t m_pStatusLabel;                // +0x68
    uint64_t m_pBreadcrumbBar;              // +0x70
    uint64_t m_pToolbar;                    // +0x78
    uint32_t m_nHeaderFlags;                // +0x80
    uint8_t m_bHeaderMode;                  // +0x84
    char m_szPath[1024];                    // +0x85..+0x484
    uint8_t m_bAutoSelect;                  // +0x485
    uint16_t m_nHistoryIndex;               // +0x486
    uint64_t m_hActiveSelection;            // +0x488
    uint64_t m_hHoverItem;                  // +0x490
    uint64_t m_pFilterCallback;             // +0x498
    uint64_t m_pSelectionCallback;          // +0x4a0
    uint64_t m_pSortState;                  // +0x4a8
    uint64_t m_pIconCache;                  // +0x4b0
    uint64_t m_pWatcher;                    // +0x4b8
    CUtlVector<IDirPickerItem*> m_vecItems; // +0x4c0

    void NormalizeAndSelectPath();          // src: client.dll:0xbb97a0
    void PopulateDirectoryList();           // src: client.dll:0xbb8cc0
    // src: guess - hides listed entries, copies directory path, updates history, and repopulates (client.dll:0xbb9510)
    void SetPath(const char* pszPath);
};
static_assert(offsetof(CDirectoryPicker, m_szPath) == 0x85, "m_szPath");
static_assert(offsetof(CDirectoryPicker, m_nHistoryIndex) == 0x486, "m_nHistoryIndex");
static_assert(offsetof(CDirectoryPicker, m_vecItems) == 0x4c0, "m_vecItems");

// client.dll:0xbb9510 (230 B)
void CDirectoryPicker::SetPath(const char* pszPath) {
    for (int i = 0; i < m_vecItems.Count(); ++i) {
        m_vecItems[i]->SetVisible(false);
    }
    m_vecItems.RemoveAll();

    _V_strncpy(m_szPath, pszPath, sizeof(m_szPath));
    NormalizeAndSelectPath();

    if (m_nHistoryIndex != 0xffff) {
        char szHistoryPath[260];
        _V_strncpy(szHistoryPath, m_szPath, sizeof(szHistoryPath));
        g_pDirHistoryEntries[m_nHistoryIndex].m_sPath.Set(szHistoryPath);
    }

    PopulateDirectoryList();
}

} // namespace panorama
