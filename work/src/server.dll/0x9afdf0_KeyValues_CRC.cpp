// FUN_9afdf0 (server.dll 0x9afdf0, 480 B; client.dll 0x908600): CRC32 over a KeyValues tree - lower-cased key names
// (including the terminator) and the typed values, recursing into subkeys. Called only by itself and by server.dll 0x9affd0.
// guess: name KeyValues_ProcessCRC (no string evidence).
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast (owner ruling 2026-11-28).
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include "../../include/source2/color.h"
#include "../../include/source2/tier1/keyvalues.h"

typedef uint32_t CRC32_t;
void CRC32_ProcessBuffer(CRC32_t* pulCRC, const void* p, int len); // src: server.dll:0xbfc7a0, client.dll:0xc20780

void KeyValues_ProcessCRC(KeyValues* pKV, CRC32_t* pCRC, bool bSkipName)
{
    if (!bSkipName) {
        const char* pszName = pKV->GetName();
        for (;;) {
            char c = (char)tolower((unsigned char)*pszName);
            CRC32_ProcessBuffer(pCRC, &c, 1);
            if (!*pszName)
                break;
            ++pszName;
        }
    }

    switch (pKV->GetDataType()) {
    case KeyValues::TYPE_NONE:
        for (KeyValues* pSub = pKV->GetFirstSubKey(); pSub; pSub = pSub->GetNextKey()) {
            KeyValues_ProcessCRC(pSub, pCRC, false);
        }
        break;
    case KeyValues::TYPE_STRING: {
        const char* pszValue = pKV->GetString();
        CRC32_ProcessBuffer(pCRC, pszValue, (int)strlen(pszValue) + 1);
        break;
    }
    case KeyValues::TYPE_INT: {
        int nValue = pKV->GetInt();
        CRC32_ProcessBuffer(pCRC, &nValue, sizeof(nValue));
        break;
    }
    case KeyValues::TYPE_UINT64: {
        uint64_t nValue = pKV->GetUint64();
        CRC32_ProcessBuffer(pCRC, &nValue, sizeof(nValue));
        break;
    }
    case KeyValues::TYPE_FLOAT: {
        float flValue = pKV->GetFloat();
        CRC32_ProcessBuffer(pCRC, &flValue, sizeof(flValue));
        break;
    }
    case KeyValues::TYPE_COLOR: {
        int nColor = pKV->GetColor(nullptr, Color(0, 0, 0, 0)).GetRawColor();
        CRC32_ProcessBuffer(pCRC, &nColor, sizeof(nColor));
        break;
    }
    default:
        break;
    }
}
