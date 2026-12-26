#pragma once
// src: imp:tier0.dll!g_pMemAlloc & Source 2 tier0 IMemAlloc vtable (verified across work/protos/tier0_new.h, CLZSS::Compress, CGameSystemReallocatingFactory, Panorama UI events)
// The allocator interface alone (moved out of tier0_memalloc.h unchanged), so that tier1 containers can call
// g_pMemAlloc without pulling in the global operator new/delete definitions of tier0_memalloc.h.

#include <stddef.h>
#include <stdint.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0; // slot 0 (+0x00)
    virtual void* Alloc(size_t nSize) = 0;                                          // slot 1 (+0x08)
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0; // slot 2 (+0x10)
    virtual void* Realloc(void* pMem, size_t nSize) = 0;                            // slot 3 (+0x18)
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;      // slot 4 (+0x20)
    virtual void Free(void* pMem) = 0;                                              // slot 5 (+0x28)
    // Slots 6..50: map of tier0.dll (build 552) RTTI vtables IMemAlloc 0xcc210 / CStdMemAlloc 0xcd270 / CHeapMemAlloc 0xcc3b0,
    // evidence per slot in work/cal/hs3/memalloc/slots.tsv. Names: public SDK (hl2sdk-dota / hl2sdk-cs2 memalloc.h) where the
    // body or the callers fit, `guess:` otherwise. Stub slots are declared `()`; the public signature is in the comment.
    // Cross-check (hs4 2026-11-29, work/cal/hs4/memalloc/slots_rederived.tsv): the mac552 / linux552 libtier0 vtables of
    // CStdMemAlloc (declaration order, 60 slots = 56 IMemAlloc + 4 IMemAlloc_Internal) give the same order for all 51
    // slots; they have four extra aligned-allocation virtuals (Itanium 1, 5, 9, 13) that this Windows build lacks.
    // Slots 0 / 2 / 4 are really overloads of Alloc / Realloc / Free taking `const AllocInfo_t&` (mac552 string
    // "CStdMemAlloc<...>::NoteAlloc(MemAllocHeader_t *, size_t, const AllocInfo_t &, const CCallStackCapture &)": the
    // second parameter of Itanium slot 4 is forwarded there); the *_Debug spellings above are kept because private
    // IMemAlloc copies under work/src use them.
    virtual void* AllocDirect(size_t nSize) = 0;                 // slot 6 (+0x30) guess: alloc that skips the small-block path of Alloc; CHeapMemAlloc forwards to slot 1; own name (not grouped with Alloc)
    virtual void* ReallocDirect(void* pMem, size_t nSize) = 0;   // slot 7 (+0x38) guess: realloc of the 6/7/8 group; CHeapMemAlloc forwards to slot 3
    virtual void FreeDirect(void* pMem) = 0;                     // slot 8 (+0x40) guess: free of the 6/7/8 group (body folded with Free); CHeapMemAlloc forwards to slot 5
    virtual void* RegionAlloc(uint8_t region, size_t nSize) = 0; // slot 9 (+0x48) public Source 2 SDK; callers: mov dl,0x36 ('6'); r8 = size
    virtual void RegionFree(uint8_t region, void* pMem) = 0;     // slot 10 (+0x50) guess: name (pairs with RegionAlloc; only the community Source 2 header has it and marks its Region names a guess); callers: mov dl,0x37 ('7'); r8 = pMem
    virtual int CrtSetBreakAlloc() = 0;                          // slot 11 (+0x58) stub return 0; public SDK by sequence 11..17 (int32 CrtSetBreakAlloc(int32 lNewBreakAlloc))
    virtual int CrtSetReportMode() = 0;                          // slot 12 (+0x60) stub return 0; public SDK by sequence (int CrtSetReportMode(int nReportType, int nReportMode))
    virtual int CrtIsValidHeapPointer() = 0;                     // slot 13 (+0x68) stub return 1; public SDK by sequence (int CrtIsValidHeapPointer(const void* pMem))
    virtual int CrtIsValidPointer() = 0;                         // slot 14 (+0x70) stub return 1; public SDK by sequence (int CrtIsValidPointer(const void* pMem, unsigned int size, int access))
    virtual int CrtCheckMemory() = 0;                            // slot 15 (+0x78) public SDK; CHeapMemAlloc body = HeapValidate(heap, 0, 0) != 0
    virtual int CrtSetDbgFlag() = 0;                             // slot 16 (+0x80) stub return 0; public SDK by sequence (int CrtSetDbgFlag(int nNewFlag))
    virtual void CrtMemCheckpoint() = 0;                         // slot 17 (+0x88) stub ret; public SDK by sequence (void CrtMemCheckpoint(_CrtMemState* pState))
    virtual void* CrtSetReportFile() = 0;                        // slot 18 (+0x90) guess: stub return 0; one of the three remaining value-returning Crt* virtuals of the public header
    virtual void* CrtSetReportHook() = 0;                        // slot 19 (+0x98) guess: stub return 0; see slot 18
    virtual int CrtDbgReport() = 0;                              // slot 20 (+0xa0) guess: stub return 0; see slot 18
    virtual size_t GetSize(void* pMem) = 0;                      // slot 21 (+0xa8) public SDK; CHeapMemAlloc body = HeapSize(heap, 0, pMem); 20 client / 42 server callers
    virtual void DumpStatsFileBase(const char* pchFileBase) = 0; // slot 22 (+0xb0) public SDK; "memstats_%d.txt", ".txt", "IMemAlloc::DumpStats: could not open output file %s"; caller client.dll:0x20c32b
    virtual void Unk_23() = 0;                                   // slot 23 (+0xb8) uncalled stub: ret
    virtual void Unk_24() = 0;                                   // slot 24 (+0xc0) uncalled stub: xor eax,eax; ret
    virtual void GlobalMemoryStatus(size_t* pUsedMemory, size_t* pFreeMemory) = 0; // slot 25 (+0xc8) guess: body zeroes two 64-bit outs when both non-null (public SDK name, other position)
    virtual void Unk_26() = 0;                                   // slot 26 (+0xd0) uncalled stub: ret
    virtual void Unk_27() = 0;                                   // slot 27 (+0xd8) uncalled stub: ret
    virtual void Unk_28() = 0;                                   // slot 28 (+0xe0) uncalled stub: ret
    virtual int Unk_29() = 0;                                    // slot 29 (+0xe8) uncalled stub: mov eax,-1; ret (unnamed in the public Source 2 header too)
    virtual void Unk_30() = 0;                                   // slot 30 (+0xf0) uncalled stub: ret
    virtual void* LockAllocStatsForCurrentStack(uint32_t& allocid, int nUnknown) = 0; // slot 31 (+0xf8) public Source 2 SDK; body *allocid = -1, return 0; callers: lea rdx,[..]; mov r8d,1 (32-bit load: int, public header says bool)
    virtual void* LockAllocStats(uint32_t allocid) = 0;          // slot 32 (+0x100) public Source 2 SDK; callers: edx = id from slot 31, result used as pointer
    virtual void UnlockAllocStats(uint32_t allocid) = 0;         // slot 33 (+0x108) public Source 2 SDK; callers: edx = same id
    virtual uint32_t GetDebugInfoSize() = 0;                     // slot 34 (+0x110) public SDK; callers test eax
    virtual void SaveDebugInfo(void* pvDebugInfo) = 0;           // slot 35 (+0x118) public SDK; callers: rdx = buffer
    virtual void RestoreDebugInfo(const void* pvDebugInfo) = 0;  // slot 36 (+0x120) public SDK; callers: rdx = buffer
    virtual void InitDebugInfo(void* pvDebugInfo, const char* pchRootFileName, int nLine) = 0; // slot 37 (+0x128) public SDK; callers: rdx = buffer, r8 = name, r9d = 0
    virtual void CompactOnFail() = 0;                            // slot 38 (+0x130) guess: name (community Source 2 header; Valve SDK candidates at this position: CompactHeap / MemoryAllocFailed; no string); body: tail call of the pool compactor with (this, false)
    virtual void CompactIncremental() = 0;                       // slot 39 (+0x138) public SDK; body: round-robin over the 42 small-block pools under the allocator lock
    virtual void OutOfMemory(size_t nBytesAttempted) = 0;        // slot 40 (+0x140) public SDK; "***** OUT OF MEMORY! /+/ attempted allocation size: %llu ****"; noreturn body; callers pass 64-bit rdx
    virtual void* MemSetDbg(void* pMem) = 0;                     // slot 41 (+0x148) public Source 2 SDK; body: return pMem (public: void* MemSetDbg(void* pMem, size_t nSize, MemoryInfoState state))
    virtual int GetMemoryState(void* pMem) = 0;                  // slot 42 (+0x150) public Source 2 SDK; body: pMem && !(pMem & 7) ? 5 : 4 (MemoryState_Operational / MemoryState_Invalid)
    virtual void ReportBadMemory(void* pMem, int state) = 0;     // slot 43 (+0x158) public Source 2 SDK; body: report(pMem, state, GetMemoryState(pMem)), 7-way switch on the state
    virtual int GetMemoryDebugType() = 0;                        // slot 44 (+0x160) guess: uncalled stub return 0; public Source 2 name by position
    virtual size_t SetTotalAllocationSize(size_t nNewSize) = 0;  // slot 45 (+0x168) guess: exchanges this+0x4f68 (large-alloc warning threshold), returns the old value; public Source 2 name by position
    virtual size_t SetAllocationLimitSize(size_t nNewSize) = 0;  // slot 46 (+0x170) guess: exchanges this+0x4f70, returns the old value; public Source 2 name by position
    virtual ~IMemAlloc();                                        // slot 47 (+0x178) scalar deleting destructor (the only non-pure slot of the abstract vtable)
    virtual void GetAllocatorDescription(char* pBuf, int nBufSize) = 0; // slot 48 (+0x180) guess: snprintf(pBuf, nBufSize, "Heap: standard allocator\n") + per-heap text; public Source 2 name, signature from the body
    virtual bool IsStackStatsPoolsDisabled() = 0;                // slot 49 (+0x188) guess: bool stub (xor al,al); one caller per module (pool constructor); public Source 2 name by position
    virtual bool IsStackStatsEnabled() = 0;                      // slot 50 (+0x190) guess: uncalled bool stub; public Source 2 name by position
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
