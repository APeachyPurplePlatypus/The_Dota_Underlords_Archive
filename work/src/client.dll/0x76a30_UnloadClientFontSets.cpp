// src: disasm; the same loop is expanded in CSource2Client::Shutdown (client.dll:0x81b72b) for the list at client.dll:0x10a8238,
//      whose destructor calls this function (0xc703bb). guess: names
#include "source2/client_font_set.h"
#include "source2/interfaces/ifontmanager.h"
#include "source2/tier1/keyvalues.h"

// The slot of the font manager gets the name of the file. guess: name
static inline void UnloadFont(CClientFontSet* pFontSet) {
    g_pFontManager->LoadFontFile(pFontSet->m_strFontFile.Get());
    if (pFontSet->m_pKeyValues) {
        pFontSet->m_pKeyValues->deleteThis();
        pFontSet->m_pKeyValues = nullptr;
    }
}

// client.dll:0x76a30 (222 B)
void UnloadClientFontSets(CUtlVector<CClientFontSet*>& vecFontSets) {
    for (int i = 0; i < vecFontSets.Count(); ++i) {
        UnloadFont(vecFontSets[i]);
        delete vecFontSets[i];
    }
    vecFontSets.RemoveAll();
}
