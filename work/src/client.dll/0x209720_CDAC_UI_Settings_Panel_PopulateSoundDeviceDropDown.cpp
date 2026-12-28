// Fills the sound device drop-down of the settings dialog and selects the chosen or else the default device.
#define PANORAMA_GAME_INLINE_NEW
#include <string.h>
#include "../../include/source2/client_ui_settings_panel.h"
#include "../../include/source2/interfaces/isoundsystem.h"
#include "../../include/source2/panorama/dropdown.h"
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/tier1/configvalue.h"

extern "C" __declspec(dllimport) int V_UTF16ToUTF8(const wchar_t* pUTF16, char* pUTF8, int cubDestSizeInBytes, int ePolicy);

// client.dll:0x209720 (729 B)
void CDAC_UI_Settings_Panel::PopulateSoundDeviceDropDown() {
    m_SoundDevices.RemoveAll();
    g_pSoundSystem->QuerySoundDeviceInfo(&m_SoundDevices);

    CConfigValue<CUtlString> sound_device_override("sound_device_override", 2, 6);
    if (!m_pSoundDeviceDropDown)
        return;

    int nDefaultDevice = -1;
    bool bSelectDefault = true;
    m_pSoundDeviceDropDown->ClearOptions();
    for (int i = 0; i < m_SoundDevices.Count(); ++i) {
        panorama::CLabel* pOption = new panorama::CLabel(m_pSoundDeviceDropDown, m_SoundDevices[i].m_szFriendlyName);
        pOption->SetText(m_SoundDevices[i].m_szFriendlyName, 0);
        m_pSoundDeviceDropDown->AddOption(pOption);

        char szDeviceID[256];
        V_UTF16ToUTF8(m_SoundDevices[i].m_wszDeviceID, szDeviceID, sizeof(szDeviceID), 4);
        pOption->m_pPanel->SetAttribute("value", szDeviceID);
        if (strcmp(sound_device_override.Get().Get(), szDeviceID) == 0) {
            m_pSoundDeviceDropDown->SetSelected(m_SoundDevices[i].m_szFriendlyName, true);
            m_pSoundDeviceDropDown->UpdateSelection(true);
            bSelectDefault = false;
        }
        if (m_SoundDevices[i].m_bDefault && nDefaultDevice < 0)
            nDefaultDevice = i;
    }

    if (bSelectDefault && nDefaultDevice >= 0) {
        m_pSoundDeviceDropDown->SetSelected(m_SoundDevices[nDefaultDevice].m_szFriendlyName, true);
        m_pSoundDeviceDropDown->UpdateSelection(true);
    }
}
