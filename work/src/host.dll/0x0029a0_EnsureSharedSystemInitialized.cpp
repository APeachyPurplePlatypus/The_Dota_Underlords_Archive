// host.dll 0x0029a0 (30 B): runs the shared-subsystem initialisation (host.dll 0x29ad30) unless the byte at 0x3a8ad8 is
// set, then sets the NEXT byte (0x3a8ad9). rf1 2026-11-29: the row was bound to work/src/tus/shared_script_and_reg_g17.cpp,
// which tests and sets ONE flag (ra1 reference-target audit: one symbol, two shipped targets).
// guess: function name (from that source); the two flags are named by address until their owner is known.
extern bool g_b_3a8ad8;
extern bool g_b_3a8ad9;
void FUN_29ad30();

void EnsureSharedSystemInitialized() {
    if (!g_b_3a8ad8) {
        FUN_29ad30();
        g_b_3a8ad9 = true;
    }
}
