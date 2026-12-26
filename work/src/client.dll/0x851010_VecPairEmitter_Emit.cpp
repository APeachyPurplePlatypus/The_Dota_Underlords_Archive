// src: guess - forwards two Vector members (+0x08, +0x14) and int (+0x58) to client.dll:0x850b70
// client.dll:0x851010 (64 B)
#include <stdint.h>

struct Vec3 {
    float x;
    float y;
    float z;
};

struct VecPairEmitter {
    uint64_t m_pMeta;        // +0x00
    Vec3 m_vecFirst;         // +0x08
    Vec3 m_vecSecond;        // +0x14
    uint32_t m_aState[14];   // +0x20..+0x58 // RULE-EXCEPTION: filler-member, local single-function view of emitter struct
    int32_t m_nParam;        // +0x58

    void Emit();
};

extern void EmitVecPair(Vec3 vecFirst, Vec3 vecSecond, int32_t nParam); // src: client.dll:0x850b70

void VecPairEmitter::Emit() {
    EmitVecPair(m_vecFirst, m_vecSecond, m_nParam);
}
