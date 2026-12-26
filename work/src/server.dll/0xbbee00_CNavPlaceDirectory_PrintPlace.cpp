// src: public Source SDK 2013 game/server/nav_file.cpp CNavMesh::PrintAllPlaces, NameToPlace; str "There are no entries in the Place database.\n"
#include <string.h>
#include "source2/server_nav_concommands.h"
#include "source2/tier1/utlvector.h"

// src: public Source SDK game/server/util.h
inline bool FStrEq(const char* sz1, const char* sz2)
{
    return (sz1 == sz2 || strcmp(sz1, sz2) == 0);
}

inline uint32_t ServerNavCmdDetail::CNavPlaceDirectory::NameToPlace(const char* pszName) const
{
    uint32_t nPlace = 0;
    while (nPlace < m_placeCount) {
        const char* pszPlaceName = m_placeName[nPlace];
        ++nPlace; // place 0 is the undefined place
        if (FStrEq(pszPlaceName, pszName))
            return nPlace;
    }
    return 0;
}

// server.dll:0xbbf2e0 (41 B)
static int __cdecl StringSort(const char* const* p1, const char* const* p2)
{
    return strcmp(*p1, *p2);
}

// server.dll:0xbbee00 (765 B): prints all place names in alphabetic order, with an arrow at the current place
void ServerNavCmdDetail::CNavPlaceDirectory::PrintPlace(uint32_t nPlace)
{
    if (m_placeCount == 0) {
        Msg("There are no entries in the Place database.\n");
        return;
    }

    CUtlVector<const char*> placeNames;
    for (uint32_t i = 0; i < m_placeCount; ++i)
        placeNames.AddToTail(m_placeName[i]);
    placeNames.Sort(StringSort);

    for (int i = 0; i < placeNames.Count(); ++i) {
        if (NameToPlace(placeNames[i]) == nPlace)
            Msg("--> %-26s", placeNames[i]);
        else
            Msg("%-30s", placeNames[i]);
        if ((i + 1) % 3 == 0)
            Msg("\n");
    }
    Msg("\n");
}
