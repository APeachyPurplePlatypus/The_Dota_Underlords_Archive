// src: RTTI (.?AVCSoundControllerImp@@ in client.dll & server.dll)
// Reconstructed Source 2 CSoundControllerImp straight-line methods (2 RVAs in client.dll + twin in server.dll):
//   PlayPatchParam (0x89b380, 30 B), SoundDestroyAll (0x89b3a0, 70 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

struct SoundPatchVector3_t {
    uint64_t m_xy;
    uint32_t m_z;
};

struct CSoundPatchEntry {
    void OnEntityEvent(void* p); // src: client.dll:0x8997e0
};

class CSoundControllerImp {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void DispatchSoundParam(void* pA, void* pB, uint64_t nXY, uint32_t nZ); // slot 19 (+0x98)

    uint8_t m_OpaqueControllerHead[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CSoundControllerImp prefix before m_nPatchCount (+0x20)
    int32_t m_nPatchCount;                // +0x20
    CSoundPatchEntry** m_ppPatches;       // +0x28

    void PlayPatchParam(void* pA, void* pB, const SoundPatchVector3_t& vec);
    void SoundDestroyAll(void* pArg);
};
static_assert(offsetof(CSoundControllerImp, m_nPatchCount) == 0x20, "m_nPatchCount offset");
static_assert(offsetof(CSoundControllerImp, m_ppPatches) == 0x28, "m_ppPatches offset");

// client.dll:0x89b380 (30 B)
void CSoundControllerImp::PlayPatchParam(void* pA, void* pB, const SoundPatchVector3_t& vec) {
    DispatchSoundParam(pA, pB, vec.m_xy, vec.m_z);
}

// client.dll:0x89b3a0 (70 B), server.dll:0x9599e0 (70 B)
void CSoundControllerImp::SoundDestroyAll(void* pArg) {
    for (int32_t i = m_nPatchCount - 1; i >= 0; --i) {
        m_ppPatches[i]->OnEntityEvent(pArg);
    }
}
