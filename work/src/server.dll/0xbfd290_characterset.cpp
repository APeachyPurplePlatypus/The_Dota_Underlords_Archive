// src: Source SDK tier1/characterset.cpp (verified against server.dll:0xbfd290)
#include <string.h>

struct characterset_t {
    char set[256];
};

void CharacterSetBuild(characterset_t *pSetBuffer, const char *pszSetString) {
    if (!pSetBuffer || !pszSetString) {
        return;
    }
    memset(pSetBuffer->set, 0, sizeof(pSetBuffer->set));
    int i = 0;
    while (pszSetString[i]) {
        pSetBuffer->set[(int)pszSetString[i]] = 1;
        i++;
    }
}
