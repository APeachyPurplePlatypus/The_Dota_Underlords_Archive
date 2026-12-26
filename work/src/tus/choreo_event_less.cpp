// src: public Source SDK 2013 game/shared/choreoscene.cpp EventLess, the order of the pending event tree in
//      CChoreoScene::Think (server.dll:0xb06330, client.dll:0xa3a8f0)

#include <string.h>

#include "source2/choreo_scene.h"

bool EventLess(const CChoreoScene::ActiveList& al0, const CChoreoScene::ActiveList& al1) {
    CChoreoEvent* event0 = al0.e;
    CChoreoEvent* event1 = al1.e;

    if (event0->GetStartTime() < event1->GetStartTime()) {
        return true;
    } else if (event0->GetStartTime() > event1->GetStartTime()) {
        return false;
    } else {
        // the event that ends later comes first
        if (event0->HasEndTime() && event1->HasEndTime()) {
            if (event0->GetEndTime() > event1->GetEndTime()) {
                return true;
            } else if (event0->GetEndTime() < event1->GetEndTime()) {
                return false;
            }
        }
    }

    CChoreoActor* a0 = event0->GetActor();
    CChoreoActor* a1 = event1->GetActor();
    if (!a0 || !a1 || a0 != a1) {
        return strcmp(event0->GetName(), event1->GetName()) == -1;
    }

    CChoreoChannel* c0 = event0->GetChannel();
    CChoreoChannel* c1 = event1->GetChannel();
    if (!c0 || !c1 || c0 != c1) {
        return strcmp(event0->GetName(), event1->GetName()) == -1;
    }

    // both channels belong to the same actor, so the channel order is well defined
    int nIndex0 = a0->FindChannelIndex(c0);
    int nIndex1 = a1->FindChannelIndex(c1);
    return nIndex0 < nIndex1;
}
