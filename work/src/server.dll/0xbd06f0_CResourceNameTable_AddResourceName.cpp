// src: CResourceNameTable::AddResourceName (guess: name; called at server.dll:0x73cbc8
//      right after FindToken returns -1; uses FixupResourceName 0xbcfc00, CBufferString::ExtractFilePath,
//      CBufferString::Insert, CBufferString::StripExtension, V_GetFileExtension);
//      server.dll:0xbd06f0 (683 B), client.dll:0xbf2180 (683 B).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1_resource_name_table.h"
#include "source2/tier1/kv3_textparser.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* path); // src: imp:tier0.dll!V_GetFileExtension
}

// src: server.dll:0xbcfc00 / client.dll:0xbf19b0 (tier1_resourcename_fixup.cpp)
bool FixupResourceName(const char* pName, CBufferString* pOut);

// server.dll:0xbd06f0 / client.dll:0xbf2180 (683 B)
int32_t CResourceNameTable::AddResourceName(const char* pszName) {
    CBufferStringFixed<200> fixedName;
    if (!FixupResourceName(pszName, &fixedName)) {
        return -1;
    }

    uint16_t nFound = m_FullNameTable.Find(fixedName.Get()).m_Id;
    if (nFound != 0xFFFFu) {
        return nFound;
    } else {
        CResourceSymbol sym = m_FullNameTable.AddString(fixedName.Get());
        if (m_nEntryCount <= static_cast<int>(sym.m_Id)) {
            int nNeed = static_cast<int>(sym.m_Id) + 1;
            if (m_nEntryCount < nNeed) {
                InsertMultipleBefore(m_nEntryCount, nNeed - m_nEntryCount);
            }
        }

        uint16_t nId = sym.m_Id;
        ResourceNameTableEntry_t& entry = m_pEntries[nId];
        CBufferStringFixed<200> dirBuf;
        dirBuf.ExtractFilePath(fixedName.Get());

        const char* pszBase = fixedName.Get() + dirBuf.Length();
        CBufferStringFixed<200> baseBuf;
        baseBuf.Set(pszBase);
        baseBuf.StripExtension();

        const char* pszExt = V_GetFileExtension(fixedName.Get());
        entry.m_DirSymbol = m_DirTable.AddString(dirBuf.Get());
        entry.m_BaseName = baseBuf.Get();
        entry.m_ExtSymbol = m_ExtTable.AddString(pszExt);

        return nId;
    }
}
