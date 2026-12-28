// src: RTTI (.?AVCTextInputSuggestRadixTrie@panorama@@, .?AV?$CTextInputSuggestRadixTree@VCPickledRadixTrie@@@panorama@@,
//            .?AVITextInputSuggest@panorama@@, .?AVCPickledRadixTrie@@);
//      called by tenfoot_text_hotspots (client.dll:0xbc0620 @ 0xbc0634);
//      verified against client.dll:0xbc0b80 (174 B, 1 chunk).
// Canonical recipe: area=panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/particleslib_radix.h"

namespace panorama {

// src: client.dll:0xbc0b80 (174 B)
ITextInputSuggest* CreateTextInputSuggest(int eLanguage) {
    CTextInputSuggestRadixTrie* pSuggest = new CTextInputSuggestRadixTrie();
    if (!pSuggest->BInit(eLanguage)) {
        delete pSuggest;
        return nullptr;
    }
    return pSuggest;
}

} // namespace panorama
