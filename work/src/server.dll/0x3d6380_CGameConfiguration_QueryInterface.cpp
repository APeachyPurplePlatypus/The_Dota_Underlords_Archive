// src: RTTI CGameConfiguration / str "GameConfigServerV001"
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* a, const char* b);
class CGameConfiguration {
public:
    virtual ~CGameConfiguration();
    void* QueryInterface(const char* pName, int* pReturnCode);
};
void* CGameConfiguration::QueryInterface(const char* pName, int* pReturnCode)
{
    if (V_stricmp_fast("GameConfigServerV001", pName) == 0)
        return this;
    return 0;
}
