// The map of the running HTTP requests of CSteamController: the removal fix-up of its tree
// src: CSteamController::m_mapHTTPRequests (source2/client_steam_controller.h)
#include "source2/client_steam_controller.h"

// client.dll:0x318200 (1,195 B); BYieldingSendHTTPRequest (0x3169c0) reaches it through CUtlRBTree::Unlink (0x317d00)
template void CUtlRBTree<CUtlMap<HTTPRequestHandle, CSteamController::PendingHTTPRequest_t>::Node_t, unsigned short,
                         CUtlMap<HTTPRequestHandle, CSteamController::PendingHTTPRequest_t>::CKeyLess>::RemoveRebalance(unsigned short);
