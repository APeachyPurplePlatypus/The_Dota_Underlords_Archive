// src: RTTI .?AVCSave@@ / .?AVCRestore@@ (server.dll & client.dll). CSave stores its own vtables first (a written
//      destructor), CRestore does not (the implicit one).
#include "source2/csave_crestore.h"

// Expanded in both destructors; the out-of-line deleting form is server.dll:0x7395d0 (work/src/tus/saverestore_shared_g12.cpp).
inline CSaveRestoreShared::~CSaveRestoreShared() {
    ResetSharedState(0, "");
    if (m_pData) {
        delete m_pData;
    }
}

// server.dll:0x737bc0 (298 B)
CSave::~CSave() {
}

// Emits the vtables and with them the destructor server.dll:0x7271b0 (277 B).
CRestore::CRestore() = default;
