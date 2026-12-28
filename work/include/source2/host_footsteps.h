#pragma once
// src: host.dll:0x1e6400 (CFootstepSoundsTable::ParseSurfaceSounds);
//      RTTI (.?AVCFootstepSoundsTable@@), str "walkleft", "walkright", "runleft", "runright"
// Reconstructed Source 2 header: host_footsteps.h (standalone host.dll header).

#include <stddef.h>
#include <stdint.h>

struct FootstepKV3MemberName_t {
    uint32_t m_nHash;
    const char* m_pszName;

    FootstepKV3MemberName_t(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
};
static_assert(sizeof(FootstepKV3MemberName_t) == 0x10, "FootstepKV3MemberName_t size");

struct CFootstepKV3 {
    CFootstepKV3* FindMember(const FootstepKV3MemberName_t& name, int* pOutIndex); // src: host.dll:0x280390
    const char* GetString(const char* pszDefault);                                 // src: host.dll:0x281aa0
};

class ISoundEventHashLookup {
public:
    virtual uint32_t HashSoundEventName(const char* pszName) = 0; // +0x00 (slot 0)
};

class ISoundOpSystemHost {
public:
    virtual void Slot0() = 0;
    ISoundEventHashLookup* m_pHashLookup; // +0x08 (secondary interface at +0x08)
};

struct CSoundOpSystemBaseA {
    virtual void SlotA0() = 0;
};

struct CSoundOpSystemBaseB {
    virtual uint32_t LookupSoundEventHash(const char* pszName) = 0; // +0x00 on subobject at +0x08
};

struct CSoundOpSystemHost : public CSoundOpSystemBaseA, public CSoundOpSystemBaseB {};

extern CSoundOpSystemHost* g_pSoundOpSystemHost; // src: host.dll:0x3a7e80

struct FootstepSoundHashes_t {
    uint32_t m_nWalkLeft;  // +0x00
    uint32_t m_nWalkRight; // +0x04
    uint32_t m_nRunLeft;   // +0x08
    uint32_t m_nRunRight;  // +0x0c

    // src: host.dll:0x1e7650 (CUtlVector<footstep_sounds_t>::InsertMultipleBefore fills all 4 hashes with -1;
    //      RTTI .?AV?$CSurfacePropDataTable@Ufootstep_sounds_t@@@@ @ host.dll:0x33de68)
    FootstepSoundHashes_t()
        : m_nWalkLeft(0xffffffffu),
          m_nWalkRight(0xffffffffu),
          m_nRunLeft(0xffffffffu),
          m_nRunRight(0xffffffffu) {}
};
static_assert(sizeof(FootstepSoundHashes_t) == 0x10, "FootstepSoundHashes_t size");

// src: RTTI .?AVCFootstepSoundsTable@@ (host.dll:0x1e6400)
class CFootstepSoundsTable {
public:
    void* m_pReserved00;                  // +0x00
    int32_t m_nSurfaceCount;              // +0x08
    int32_t m_nPad0c;                     // +0x0c
    FootstepSoundHashes_t* m_pSurfaces;   // +0x10

    void ParseSurfaceSounds(int nSurfaceIndex, CFootstepKV3* pKV3); // src: host.dll:0x1e6400 (499B)
};
static_assert(offsetof(CFootstepSoundsTable, m_pSurfaces) == 0x10, "CFootstepSoundsTable::m_pSurfaces");
