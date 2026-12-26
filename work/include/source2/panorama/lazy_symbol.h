#pragma once
// A panorama symbol global that is resolved on first use.
// src: client.dll:0xaff520 (resolver, called when the 16-bit id is still 0xffff); 0x1d0920, 0x0baf80 (users).
// guess: type and method names (the pattern is `id != 0xffff ? &sym : Resolve()` followed by a 16-bit copy).
#include "panorama_types.h"

namespace panorama {

struct CLazyPanoramaSymbol {
    CPanoramaSymbol m_Sym;

    // Makes the symbol at once, or puts it on the pending list while there is no UI engine. src: client.dll:0xaff390
    CLazyPanoramaSymbol(const char* pchName);

    const CPanoramaSymbol* Resolve(); // src: client.dll:0xaff520
    inline const CPanoramaSymbol& Get()
    {
        const CPanoramaSymbol* pSym = (m_Sym.m_nId != 0xFFFFu) ? &m_Sym : Resolve();
        return *pSym;
    }
};

} // namespace panorama
