// src: client.dll batch 27 (gem-w4 r15) - panorama.lib CUIPanelEvent1 dispatchers
// Canonical tier1/panorama recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stdint.h>
#include "source2/panorama_event_parse.h"

namespace panorama {

// src: str "FileOpenDialogFilesSelected" (client.dll:0x104dd64)
class FileOpenDialogFilesSelected {
public:
    static CUIEventType s_EventType;
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* pszFiles) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pszFiles);
    }
};

// src: str "FileOpenDialogSelectFile" (client.dll:0x104dd54)
class FileOpenDialogSelectFile {
public:
    static CUIEventType s_EventType;
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, uint32_t nIndex) {
        return new CUIPanelEvent1<uint32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nIndex);
    }
};

// src: str "FileOpenDialogDoubleClickFile" (client.dll:0x104dd58)
class FileOpenDialogDoubleClickFile {
public:
    static CUIEventType s_EventType;
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, uint32_t nIndex) {
        return new CUIPanelEvent1<uint32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nIndex);
    }
};

// --- 0xbb9200 (212 B) ---
extern void CloseDialog_af6830(IUIPanelClient* pSelf, float flDelay); // src: client.dll:0xaf6830

struct CFileDialog_bb9200 {
    uint8_t m_Lead[0x48c];
    uint8_t m_nFlags; // +0x48c
};

// src: str "FileOpenDialogFilesSelected" (client.dll:0xbb9200, 212 B)
void FileDialogSelectAndClose_bb9200(IUIPanelClient* pSelf, const char* pszFile) {
    reinterpret_cast<CFileDialog_bb9200*>(pSelf)->m_nFlags |= 1;
    UIEngine()->DispatchEvent(FileOpenDialogFilesSelected::MakeEvent(pSelf, pszFile));
    CloseDialog_af6830(pSelf, 0.0f);
}

// --- 0xbb8170 (248 B) & 0xbb8070 (256 B) ---
struct CFileOpenDialogEntryArg {
    void* m_pOwner;
    uint32_t m_nIndex; // +0x08
};

extern bool OnEntryEvent_074440(IUIPanelClient* pSelf, const CFileOpenDialogEntryArg* pArg); // src: client.dll:0x074440
extern bool OnEntryEvent_afbad0(IUIPanelClient* pSelf, const CFileOpenDialogEntryArg* pArg); // src: client.dll:0xafbad0

// src: RTTI CFileOpenDialogEntry@panorama (client.dll:0xbb8170, 248 B)
bool FileOpenDialogEntry_OnSelect_bb8170(IUIPanelClient* pSelf, const CFileOpenDialogEntryArg* pArg) {
    IUIEvent* pEvent = FileOpenDialogSelectFile::MakeEvent(pSelf, pArg->m_nIndex);
    UIEngine()->DispatchEvent(pEvent);
    return OnEntryEvent_074440(pSelf, pArg);
}

// src: RTTI CFileOpenDialogEntry@panorama (client.dll:0xbb8070, 256 B)
bool FileOpenDialogEntry_OnDoubleClick_bb8070(IUIPanelClient* pSelf, const CFileOpenDialogEntryArg* pArg) {
    IUIEvent* pEvent = FileOpenDialogDoubleClickFile::MakeEvent(pSelf, pArg->m_nIndex);
    UIEngine()->DispatchEventAsync(0.0001f, pEvent);
    return OnEntryEvent_afbad0(pSelf, pArg);
}

// --- 0xbb6090 (259 B) ---
// src: str "FileOpenDialogFilesSelected" (client.dll:0xbb6090, 259 B)
bool FileDialogCancel_bb6090(IUIPanelClient* pSelf) {
    UIEngine()->DispatchEvent(FileOpenDialogFilesSelected::MakeEvent(pSelf, ""));
    CloseDialog_af6830(pSelf, 0.0f);
    return true;
}

} // namespace panorama
