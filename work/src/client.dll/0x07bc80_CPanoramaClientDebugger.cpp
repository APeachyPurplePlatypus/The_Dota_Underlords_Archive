// src: RTTI (.?AVCPanoramaClientDebugger@@ in client.dll:0x07bc80)
// Reconstructed CPanoramaClientDebugger::~CPanoramaClientDebugger.

#include "../../include/source2/client_panorama_client_debugger.h"

CPanoramaClientDebugger::~CPanoramaClientDebugger() {
    if (m_pTarget) {
        m_pTarget->DetachDebugger(1);
    }
}
