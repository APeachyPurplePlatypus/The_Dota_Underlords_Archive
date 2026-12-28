// src: event "DACMapPropEditorDiscardChanges", job "CDAC_UI_EquipControl::GoBackToDashboard" (the shipped name)
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_dac_map_prop_editor.h"
#include "../../include/source2/gcsdk_job_lambda.h"

extern int32_t g_nPropEditorState; // src: client.dll:0x115a354; guess: name

// The capture default is kept although nothing is captured: a lambda without one also gets a conversion to a function
// pointer, which calls the body a second time, and the body then stays a call in slot 7 of the job.
// client.dll:0x0cf100
bool CDAC_DB_Page_Map_Prop_Editor::OnDiscardChanges() {
    GCSDK::StartLambdaJob("CDAC_UI_EquipControl::GoBackToDashboard", [=] { g_nPropEditorState = 1; });
    return true;
}
