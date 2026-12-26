// src: RTTI .?AVCPointHintUi@@ slot 10.
#include "source2/server_point_hint_ui.h"
#include "source2/server_entity_handle_list.h"

void BaseEntityUpdateOnRemove(CBaseEntity* pSelf); // src: server.dll:0x7d5ab0
extern CUtlVector<CHandle<CPointHintUi> > g_HintEntities; // src: server.dll:0x126f010; guess: name

// server.dll:0x9ea70 (363 B)
void CPointHintUi::UpdateOnRemove() {
    BaseEntityUpdateOnRemove(this);
    g_HintEntities.FindAndRemove(CHandle<CPointHintUi>(HandleFromEntity(this)));
}
