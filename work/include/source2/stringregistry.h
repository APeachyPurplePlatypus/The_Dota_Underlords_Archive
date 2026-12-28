#pragma once
// src: public Source SDK public/stringregistry.h (names of class and members); its table is a dictionary: server.dll:0xa583b0
//      (Purge), 0xa58060 (RemoveAll), 0x962720 (Find), client.dll:0x94b970 (Purge)
#include "tier1/tier1_string_less.h"
#include "tier1/utldict.h"

class CStringRegistry {
public:
    struct StringTable_t : CUtlDict<int, unsigned short> {
        StringTable_t() { m_Elements.SetLessFunc(CaseInsensitiveStringLessFunc); }
    };

    CStringRegistry() : m_pStringList(new StringTable_t) {}
    ~CStringRegistry() { delete m_pStringList; }

    unsigned short AddString(const char* stringText, int stringID); // SDK name; expanded in client.dll:0x705400
    int GetStringID(const char* stringText) const { // expanded in server.dll:0x962720 and 0x746000; client.dll:0x94b880
        unsigned short index = m_pStringList->Find(stringText);
        if (m_pStringList->IsValidIndex(index))
            return (*m_pStringList)[index];
        return -1;
    }
    const char* GetStringText(int stringID) const; // SDK name; server.dll:0xa57bc0
    void ClearStrings() { m_pStringList->RemoveAll(); }
    int Count() const { return m_pStringList ? m_pStringList->Count() : 0; } // guess: name; server.dll:0x961843

private:
    StringTable_t* m_pStringList;
};
