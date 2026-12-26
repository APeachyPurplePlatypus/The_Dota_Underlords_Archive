// src: public Source SDK 2013 tier1/utlpriorityqueue.h (body), soundenvelope.cpp (element type CSoundEnvelopeCmd*)
//   CUtlPriorityQueue<CSoundEnvelopeCmd*>::PercolateDown client.dll:0x8ac730 (270 B). CSoundControllerImp calls it at
//   client.dll:0x89a8aa; queues of other pointer types (0x8a0621) share the folded copy.
#include "../../include/source2/tier1/utlpriorityqueue.h"

struct CSoundEnvelopeCmd; // sound_controller_g11.h

template int CUtlPriorityQueue<CSoundEnvelopeCmd*>::PercolateDown(int index);
