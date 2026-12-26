// src: public Source SDK 2013 game/shared/choreoscene.cpp AllocActor / AllocChannel (server.dll:0xb05e00, 0xb05f10)

// the module calls its out-of-line operator new here (server.dll:0x993470)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/choreo_scene.h"

CChoreoActor* CChoreoScene::AllocActor() {
    CChoreoActor* a = new CChoreoActor(this);
    m_Actors.AddToTail(a);
    return a;
}

CChoreoChannel* CChoreoScene::AllocChannel() {
    CChoreoChannel* c = new CChoreoChannel();
    m_Channels.AddToTail(c);
    return c;
}
