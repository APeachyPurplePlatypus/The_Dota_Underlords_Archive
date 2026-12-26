// src: public Source SDK 2013 game/shared/choreoscene.cpp AllocEvent (server.dll:0xb06020)

// the module calls its out-of-line operator new here (server.dll:0x993470)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/choreo_event_ops_g15.h"

CChoreoEventController* ChoreoSceneRampHost_t::AllocEvent() {
    CChoreoEventController* e = new CChoreoEventController(this);
    m_Events.AddToTail(e);
    return e;
}
