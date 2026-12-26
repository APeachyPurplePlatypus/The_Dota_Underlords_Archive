// server.dll:0x8cc950 / client twin (363 B): CUtlPriorityQueue<CPhysSaveRestoreBlockHandler::QueuedItem_t>::Swap, called by
// CPhysSaveRestoreBlockHandler::Save (0x8c91d0) and QueueSave (0x8c9e50) for m_QueuedSaves.
// src: public SDK tier1/utlpriorityqueue.h and physics_saverestore.cpp. The record holds two CUtlSymbolLarge, whose user copy
//      constructor and Vector's user assignment make the element copy member by member.
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/phys_saverestore_handler.h"

template void CUtlPriorityQueue<CPhysSaveRestoreBlockHandler::QueuedItem_t>::Swap(int index1, int index2);
