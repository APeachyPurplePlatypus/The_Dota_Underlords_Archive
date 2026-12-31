#include "source2/client_multiplay_rules.h"
#include "source2/filesystem.h"
#include "source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) void Warning(const char* format, ...);
extern "C" __declspec(dllimport) void _V_strncpy(char* dest, const char* src, int maxLen);

// src: str "VoiceCommands", "scripts/voicecommands.txt" and Source SDK multiplay_gamerules.cpp
void C_MultiplayRules::LoadVoiceCommandScript()
{
    constexpr int maxItemsPerMenu = 9;
    KeyValues* commands = new KeyValues("VoiceCommands");
    if (commands->LoadFromFile(filesystem, "scripts/voicecommands.txt", "GAME")) {
        for (KeyValues* menu = commands->GetFirstSubKey(); menu; menu = menu->GetNextKey()) {
            const int menuIndex = m_VoiceCommandMenus.AddToTail();
            int itemCount = 0;
            for (KeyValues* entry = menu->GetFirstSubKey(); entry; entry = entry->GetNextKey()) {
                if (++itemCount > maxItemsPerMenu) {
                    Warning("Trying to load more than 9 menu items in voicecommands.txt, extras ignored\n");
                    continue;
                }

                VoiceCommandMenuItem_t item;
                const char* subtitle = entry->GetString("subtitle");
                _V_strncpy(item.m_szSubtitle, subtitle, sizeof(item.m_szSubtitle));
                const char* label = entry->GetString("menu_label");
                _V_strncpy(item.m_szMenuItem, label, sizeof(item.m_szMenuItem));
                m_VoiceCommandMenus[menuIndex].AddToTail(item);
            }
        }
    }
    commands->deleteThis();
}
