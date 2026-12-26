// src: RTTI CEntity2SaveRestore, str "CSaveMemory"
// src: guess - recover token pointers from the packed strings following CSaveRestoreData.
#include "source2/entity2saverestore.h"

char* CEntity2SaveRestore::ReadTokens(CSaveRestoreData* data, char* cursor, size_t tokenBytes, int count) {
    if (tokenBytes) {
        char** tokens = static_cast<char**>(m_SaveMem.Alloc(count, sizeof(char*)));
        if (!tokens) {
            m_SaveMem.Release();
            return nullptr;
        }
        data->m_nTokenCount = count;
        data->m_pTokens = tokens;
        memset(tokens, 0, count * sizeof(char*));

        for (int i = 0; i < count; ++i) {
            if (*cursor && !data->m_pTokens[i]) {
                data->m_pTokens[i] = cursor;
            }
            while (*cursor++) {
            }
        }
    } else {
        data->m_nTokenCount = 0;
        data->m_pTokens = nullptr;
    }
    return cursor;
}
