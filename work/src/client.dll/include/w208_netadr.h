// netadr_t (tier1/netadr.h layout: type, ip[4], port) and the tier0/winsock declarations its methods use.
// src: client.dll:0xc19770 SetFromString / 0xc19a00 ToString (strings "loopback", "broadcast", "%i.%i.%i.%i:%i")
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars);   // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) char* _V_strncat(char* pDest, const char* pSrc, size_t destBufferSize, int max_chars_to_copy); // src: imp:tier0.dll!_V_strncat
extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n);       // src: imp:tier0.dll!_V_strnicmp_fast
extern "C" __declspec(dllimport) int V_sscanf(const char* buffer, const char* format, ...);                     // src: imp:tier0.dll!V_sscanf
extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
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
extern "C" unsigned short __stdcall ntohs(unsigned short netshort);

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
    // src: public Source SDK tier1/netadr.h; client.dll:0x6c201c..0x6c2043
    netadr_s(unsigned int unIP = 0, uint16_t usPort = 0) {
        SetIP(unIP);
        SetPort(usPort);
        SetType(NA_IP);
    }

    unsigned int GetIPv4() const;                                 // src: client.dll:0xc19720 (host byte order); guess: name
    unsigned short GetPort() const;                               // src: client.dll:0xc19730; public Source SDK tier1/netadr.h
    bool IsValid() const;                                         // src: client.dll:0xc19740; public Source SDK tier1/netadr.h
    void Clear();
    void SetType(netadrtype_t type);                             // src: client.dll:0xc199f0
    void SetIP(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4);
    void SetIP(unsigned int unIP);                                // src: client.dll:0xc199d0
    void SetPort(unsigned short port);                            // src: client.dll:0xc199e0
    bool SetFromString(const char* psz, bool bUseDNS = false);
    void ToString(char* pchBuffer, uint32_t unBufferSize, bool baseOnly = false) const;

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

