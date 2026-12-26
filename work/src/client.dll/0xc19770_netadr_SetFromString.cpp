// src: client.dll:0xc19770 (593 B), tier1 netadr.cpp netadr_t::SetFromString;
// str "loopback" / "%d.%d.%d.%d:%d"; calls ws2_32 gethostbyname/ntohl through thunks.
// Area recipe: tier1 (14.29.30037, --profile valve, /fp:fast).
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars);   // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) char* _V_strncat(char* pDest, const char* pSrc, size_t destBufferSize, int max_chars_to_copy); // src: imp:tier0.dll!_V_strncat
extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n);       // src: imp:tier0.dll!_V_strnicmp_fast
extern "C" __declspec(dllimport) int V_sscanf(const char* buffer, const char* format, ...);                     // src: imp:tier0.dll!V_sscanf
extern "C" __declspec(dllimport) int V_atoi(const char* str);                                                   // src: imp:tier0.dll!V_atoi

#define COPY_ALL_CHARACTERS -1

template <size_t maxLenInChars>
inline void V_strcpy_safe(char (&pDest)[maxLenInChars], const char* pSrc) {
    _V_strncpy(pDest, pSrc, (int)maxLenInChars);
}

template <size_t cchDest>
inline char* V_strcat_safe(char (&pDest)[cchDest], const char* pSrc, int nMaxCharsToCopy = COPY_ALL_CHARACTERS) {
    return _V_strncat(pDest, pSrc, cchDest, nMaxCharsToCopy);
}

#define V_strnicmp _V_strnicmp_fast
#define V_memcpy memcpy

// winsock (ws2_32.dll), reached through the import thunks
struct hostent {
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    char** h_addr_list;
};
extern "C" struct hostent* __stdcall gethostbyname(const char* name);
extern "C" unsigned long __stdcall ntohl(unsigned long netlong);

inline unsigned short BigShort(unsigned short val) { return (unsigned short)((val << 8) | (val >> 8)); }
inline unsigned int BigLong(unsigned int val) { return _byteswap_ulong(val); }

typedef enum {
    NA_NULL = 0,
    NA_LOOPBACK,
    NA_BROADCAST,
    NA_IP,
} netadrtype_t;

typedef struct netadr_s {
public:
    void Clear();
    void SetIP(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4);
    void SetIP(unsigned int unIP);
    void SetPort(unsigned short port);
    bool SetFromString(const char* psz, bool bUseDNS = false);

    netadrtype_t type;
    unsigned char ip[4];
    unsigned short port;
} netadr_t;

inline void netadr_t::Clear() {
    ip[0] = ip[1] = ip[2] = ip[3] = 0;
    port = 0;
    type = NA_NULL;
}

inline void netadr_t::SetIP(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4) {
    ip[0] = b1;
    ip[1] = b2;
    ip[2] = b3;
    ip[3] = b4;
}

inline void netadr_t::SetIP(unsigned int unIP) {
    *((unsigned int*)ip) = BigLong(unIP);
}

inline void netadr_t::SetPort(unsigned short newport) {
    port = BigShort(newport);
}

// src: client.dll:0xc19770; str "%d.%d.%d.%d:%d"
bool netadr_t::SetFromString(const char* pch, bool bUseDNS) {
    Clear();
    type = NA_IP;

    if (!pch)
        return false;

    char address[128];
    V_strcpy_safe(address, pch);

    if (!V_strnicmp(address, "loopback", 8)) {
        char newaddress[128];
        type = NA_LOOPBACK;
        V_strcpy_safe(newaddress, "127.0.0.1");
        V_strcat_safe(newaddress, address + 8);

        V_strcpy_safe(address, newaddress);
    }

    if (!V_strnicmp(address, "localhost", 9)) {
        V_memcpy(address, "127.0.0.1", 9);
    }

    // Starts with a number and has a dot
    if (address[0] >= '0' && address[0] <= '9' && strchr(address, '.')) {
        int n1 = -1, n2 = -1, n3 = -1, n4 = -1, n5 = 0;
        int nRes = V_sscanf(address, "%d.%d.%d.%d:%d", &n1, &n2, &n3, &n4, &n5);
        if (nRes < 4
            || n1 < 0 || n1 > 255
            || n2 < 0 || n2 > 255
            || n3 < 0 || n3 > 255
            || n4 < 0 || n4 > 255
            || n5 < 0 || n5 > 65535)
            return false;

        SetIP(n1, n2, n3, n4);
        SetPort((uint16_t)n5);
        return true;
    }

    if (bUseDNS) {
        char* pchColon = strchr(address, ':');
        if (pchColon) {
            *pchColon = 0;
        }

        struct hostent* h = gethostbyname(address);
        if (!h || !h->h_addr_list[0])
            return false;

        SetIP(ntohl(*(int*)h->h_addr_list[0]));

        if (pchColon) {
            SetPort(V_atoi(++pchColon));
        }
        return true;
    }

    return false;
}
