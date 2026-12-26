// src: RTTI (.?AVCCommentary_SaveRestoreBlockHandler@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8105c0 (57 B).
// Reconstructed Source 2 server CCommentary_SaveRestoreBlockHandler method (1 RVA / 57 B):
//   ReadRestoreHeaders (0x8105c0, 57 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_commentary_saverestore.h"

// server.dll:0x8105c0 (57 B)
void CCommentary_SaveRestoreBlockHandler::ReadRestoreHeaders(CommentarySaveRestoreDetail::ICommentaryRestore* pRestore) {
    int16_t nVersion;
    pRestore->ReadShort(&nVersion, 1, 0);
    m_bDoLoad = (nVersion == CommentarySaveRestoreDetail::g_nCommentarySaveVersion);
}
