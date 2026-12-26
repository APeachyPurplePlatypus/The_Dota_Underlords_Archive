#pragma once
// src: RTTI (.?AVCSave@@ : .?AVCSaveRestoreShared@@, .?AVISave@@ at +0x40; .?AVCRestore@@ : .?AVCSaveRestoreShared@@,
//      .?AVIRestore@@ at +0x40; server.dll & client.dll), deleting destructors server.dll:0x737b80 / 0x73cdd0 (0x68 bytes);
//      public Source SDK 2013 game/shared/saverestore.h (class names, m_BlockStartStack).
// The two classes with their real bases. The older headers csave_writer.h / csave_block_ops.h / crestore_g11.h declare the
// interface slots under other base names; do not include them together with this one.

#include <stddef.h>
#include <stdint.h>

#include "source2/saverestore_shared_g12.h"
#include "source2/tier1/utlvector.h"

// The data methods in front of the destructor (ISave slots 0..92, IRestore slots 0..66) are not declared here.
class ISave {
public:
    virtual ~ISave() {} // slot 93 (server.dll:0x781a3c, adjustor thunk)
};

class IRestore {
public:
    virtual ~IRestore() {} // slot 67 (server.dll:0x781a48, adjustor thunk)
};

class CSave : public CSaveRestoreShared, public ISave {
public:
    ~CSave() override; // server.dll:0x737bc0 (298 B)

    CUtlVector<int32_t> m_BlockStartStack; // +0x48
    bool m_bAsync;                         // +0x60 public SDK name, guess: position (the object is 0x68 bytes)
};
static_assert(offsetof(CSave, m_BlockStartStack) == 0x48, "CSave::m_BlockStartStack");
static_assert(sizeof(CSave) == 0x68, "CSave size");

class CRestore : public CSaveRestoreShared, public IRestore {
public:
    CRestore();
    // the implicit destructor is server.dll:0x7271b0 (277 B)

    CUtlVector<int32_t> m_BlockEndStack; // +0x48
    bool m_precache;                     // +0x60 public SDK name, guess: position (the object is 0x68 bytes)
};
static_assert(offsetof(CRestore, m_BlockEndStack) == 0x48, "CRestore::m_BlockEndStack");
static_assert(sizeof(CRestore) == 0x68, "CRestore size");
