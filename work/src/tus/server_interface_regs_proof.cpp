// src: str "SoundOpSystem001" and the other 134 names of the table at server.dll:0xc72d60; read at server.dll:0xb5a57b
// Proof for include/interface_regs_server.h: ReconnectInterfaces (server.dll:0xb5a560, recorded from
// tier1_interfaces_reconnect.cpp) stays byte-identical when it is linked with the complete registration table.
// Not a source of records: the function has its row from its own file.
// Check of the table itself: python work/scripts/check_interface_regs.py
#include "tier1_interfaces_reconnect.cpp"
#include "include/interface_regs_server.h"
