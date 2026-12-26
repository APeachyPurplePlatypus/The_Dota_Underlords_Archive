// src: RTTI CDAC_GM_TechPrototypeA (FUN_21a500: zeroed 16B local passed to filler, returns out)
#include <cstdint>
#include <emmintrin.h>
struct alignas(16) V4 { uint64_t a, b; V4() { _mm_store_si128((__m128i*)this, _mm_setzero_si128()); } };
void* Fill(void*, V4*);
struct CTech { void* Tech2(void* out); };
void* CTech::Tech2(void* out) { V4 z; Fill(out, &z); return out; }
