#pragma once
// The short codes that players type in: the party code (5 characters) and the friend code (6 characters) are a 64-bit number in
// base 30. src: str "BCDFGHJKMNPQRSTVWXYZ0123456789" (client.dll:0xe47018); inline in client.dll:0x1a7bd0 and 0x1b4880
// (0x1a9670, 0x1a9800, 0x1b51d0 and 0x1b5360 filter the typed text with the same table). guess: all names
#include <stdint.h>

#include "tier1/utlstring.h"

const int k_nPartyCodeLength = 5;
const int k_nFriendCodeLength = 6;
const int k_nShortCodeBase = 30;
extern const char k_szShortCodeDigits[]; // src: client.dll:0xe47018 "BCDFGHJKMNPQRSTVWXYZ0123456789" (another file defines it: the users reload it)

inline CUtlString ShortCodeToString(uint64_t ulCode, int nMinLength) {
    char szReversed[16];
    int nLast = -1;
    while (ulCode) {
        szReversed[++nLast] = k_szShortCodeDigits[ulCode % k_nShortCodeBase];
        ulCode /= k_nShortCodeBase;
    }

    CUtlString strCode;
    for (int i = nLast + 1; i < nMinLength; ++i)
        strCode += k_szShortCodeDigits[0];
    for (int i = nLast; i >= 0; --i)
        strCode += szReversed[i];
    return strCode;
}
