// src: guess - classify media source URL/path extension into webm (2) or image (1) (client.dll:0xbb2bf0, 350 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <string.h>

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) int _V_strnicmp_fast(const char* pStr1, const char* pStr2, int nMaxLen);
}

struct CMediaPathString {
    const char* m_pString;

    const char* Get() const { return m_pString ? m_pString : ""; }
    int Length() const { return m_pString ? static_cast<int>(strlen(m_pString)) : 0; }
};

class CMediaSource {
public:
    int ClassifyMediaExtension() const;

    int m_nSourceType;        // +0x00
    CMediaPathString m_Path;  // +0x08
};

int CMediaSource::ClassifyMediaExtension() const {
    const char* pExt = nullptr;

    if (m_nSourceType == 1) {
        const char* pQuery = strstr(m_Path.Get(), "?");
        if (!pQuery) {
            pQuery = m_Path.Get() + m_Path.Length();
        }

        const char* pCur = pQuery;
        while (pCur != m_Path.Get()) {
            if (*pCur == '.') {
                pExt = pCur + 1;
                break;
            }
            --pCur;
        }
    } else {
        pExt = V_GetFileExtension(m_Path.Get());
    }

    if (!pExt) {
        return 0;
    }

    if (_V_strnicmp_fast(pExt, "webm", 4) == 0) {
        return 2;
    }

    if (_V_strnicmp_fast(pExt, "tga", 3) == 0 ||
        _V_strnicmp_fast(pExt, "png", 3) == 0 ||
        _V_strnicmp_fast(pExt, "jpg", 3) == 0 ||
        _V_strnicmp_fast(pExt, "gif", 3) == 0) {
        return 1;
    }

    return 0;
}
