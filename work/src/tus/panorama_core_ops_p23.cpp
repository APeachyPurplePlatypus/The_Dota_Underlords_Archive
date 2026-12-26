// Reconstructed Source 2 Translation Unit: panorama_core_ops_p23.cpp
// src: client.dll:0xaf6e80, 0xb91270, 0xbac7f0, 0xbb2ad0, 0xbb3740, 0xbb6390, 0xbb63b0.
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_core_ops_p23.h"

namespace panorama {

bool CPanel2DActionOps::OnSymbolActionB(void* pUnused, const char* pszName) {
    (void)pUnused;
    static_cast<IUIPanelClassActionView*>(static_cast<void*>(m_pPanel))->ApplySymbolAttrB(CPanoramaSymbol(pszName));
    return true;
}

CTextInputHandler::CTextInputHandler(void* pInitArg, const char* pszId)
    : CPanel2DInitArgBase(pInitArg, pszId) {}

int32_t CompareDebugStyleNames(const void* pA, const void* pB) {
    const char* pszB = GetDebugStyleName(pB);
    const char* pszA = GetDebugStyleName(pA);
    return strcmp(pszA, pszB);
}

void CAxisScrollGrid::DispatchAxisScroll(int32_t nAxis, void* pArg1, void* pArg2) {
    UpdateAxisScrollOffset(&m_aAxisOffsets[nAxis], &m_nScrollState, nAxis, pArg1, pArg2);
}

CVideoAudioStream::CVideoAudioStream()
    : m_pDecoder(nullptr)
    , m_nSampleRate(0)
    , m_pBufferHead(nullptr)
    , m_pBufferTail(nullptr) {
    InitStream();
}

bool CFileOpenDialogOps::OnNavigateUp() {
    NavigateUpDir();
    PopulateDirList();
    return true;
}

bool CFileOpenDialogOps::OnRefresh() {
    ClearSelection();
    RefreshView();
    return true;
}

} // namespace panorama
