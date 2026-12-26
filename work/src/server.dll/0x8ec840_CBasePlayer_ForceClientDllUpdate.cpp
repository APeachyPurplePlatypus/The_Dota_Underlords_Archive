// src: Source SDK player.cpp CBasePlayer::ForceClientDllUpdate and UTIL_RestartAmbientSounds (slot 517 of the
//      CBasePlayer vtable server.dll:0xdf6588); str "ambient_generic"; schema m_iTrain, m_fWeapon, m_fInitHUD.
#include "source2/server_entities.h"

#define TRAIN_NEW 0xc0 // src: public SDK player.h

inline CBaseEntity* FindEntityByClassname(CBaseEntity* pStartEntity, const char* pszName) {
    CEntityByClassnameIterator iter(pStartEntity, pszName, 0, 0);
    return iter.Next();
}

inline void UTIL_RestartAmbientSounds() {
    CAmbientGeneric* pAmbient = nullptr;
    do {
        pAmbient = static_cast<CAmbientGeneric*>(FindEntityByClassname(pAmbient, "ambient_generic"));
        if (pAmbient && pAmbient->m_fActive) {
            pAmbient->RestartSound();
        }
    } while (pAmbient);
}

// server.dll:0x8ec840 (127 B)
void CBasePlayer::ForceClientDllUpdate() {
    m_iTrain |= TRAIN_NEW;
    m_fWeapon = false;
    m_fInitHUD = true;
    UpdateClientData();
    UTIL_RestartAmbientSounds();
}
