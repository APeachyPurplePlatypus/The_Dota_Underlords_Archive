// FUN_00af6970 .. FUN_00af8a40; src: panorama.lib CPanel2D style panel-event handlers registered by CPanel2D::InitPanel
// (client.dll:0xafa260) under the event names "AddStyle", "RemoveStyle", "ToggleStyle", "SwitchStyle", "AddTimedStyle",
// "AddStyleAfterDelay", "RemoveStyleAfterDelay", "RemoveExpiredTimedStyles" and the set-panel-event handler
// (str "Failed to parse and set new panel event for %s=\"%s\"\n"). Each one acts only when the event's target panel is
// this panel and forwards to the IUIPanel slot. Area panorama. ("TriggerStyle" is in 0xaf8ae0_CPanel2D_EventTriggerClass.cpp.)
#include "../../include/source2/panorama_panel2d.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

namespace panorama {

// client.dll:0xaf6970
bool CPanel2D::EventAddClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->AddClass(pchClass);
        return true;
    }
    return false;
}

// client.dll:0xaf6a10
bool CPanel2D::EventAddClassAfterDelay(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass, float flPreDelay)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->AddClassAfterDelay(pchClass, flPreDelay);
        return true;
    }
    return false;
}

// client.dll:0xaf6b50
bool CPanel2D::EventAddTimedClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass, float flDuration, float flPreDelay)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->AddTimedClass(pchClass, flDuration, flPreDelay);
        return true;
    }
    return false;
}

// client.dll:0xaf8340
bool CPanel2D::EventRemoveExpiredTimedClasses(const CPanelPtr<IUIPanel>& pPanel)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->RemoveExpiredTimedClasses();
        return true;
    }
    return false;
}

// client.dll:0xaf83e0
bool CPanel2D::EventRemoveClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->RemoveClass(pchClass);
        return true;
    }
    return false;
}

// client.dll:0xaf8480
bool CPanel2D::EventRemoveClassAfterDelay(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass, float flPreDelay)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->RemoveClassAfterDelay(pchClass, flPreDelay);
        return true;
    }
    return false;
}

// client.dll:0xaf8800
bool CPanel2D::EventSetPanelEvent(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent, const char* pchValue)
{
    if (!ParsePanelEvent(pchEvent, pchValue, m_pPanel->GetJavaScriptContextParent()))
        Msg("Failed to parse and set new panel event for %s=\"%s\"\n", pchEvent, pchValue);
    return true;
}

// client.dll:0xaf8970
bool CPanel2D::EventSwitchClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchAttribute, const char* pchClass)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->SwitchClass(pchAttribute, pchClass);
        return true;
    }
    return false;
}

// client.dll:0xaf8a40
bool CPanel2D::EventToggleClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->ToggleClass(pchClass);
        return true;
    }
    return false;
}

} // namespace panorama
