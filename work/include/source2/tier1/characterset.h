#pragma once
// src: public/tier1/characterset.h (Source SDK 2013); set[] indexed at server.dll:0xbebc49 (CUtlBuffer::ParseToken)
struct characterset_t {
    char set[256];
};

// This is essentially a strpbrk() using a precalculated lookup table
extern void CharacterSetBuild(characterset_t* pSetBuffer, const char* pSetString);

#define IN_CHARACTERSET(SetBuffer, character) ((SetBuffer).set[(unsigned char)(character)])
