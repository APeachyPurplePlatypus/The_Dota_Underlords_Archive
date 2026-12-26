// src: RTTI (.?AV?$CConCommandMemberAccessor@VCViewRender@@@@,
//            .?AV?$CConCommandMemberAccessor@VC_Peer2PeerGenericMessages@@@@,
//            .?AV?$CConCommandMemberAccessor@VCFPSStats@@@@ in client.dll);
//      disasm client.dll:0x6d4610, 0x812500, 0x835010 (92 B x3, Track B legacy src=None rebinds);
//      reads frozen source2/client_dac_ui_match_over_screen.h read-only.
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/client_dac_ui_match_over_screen.h"

class CViewRender;
class C_Peer2PeerGenericMessages;
class CFPSStats;

template class CConCommandMemberAccessor<CViewRender>;
template class CConCommandMemberAccessor<C_Peer2PeerGenericMessages>;
template class CConCommandMemberAccessor<CFPSStats>;
