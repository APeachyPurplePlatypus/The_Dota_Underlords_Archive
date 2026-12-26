// src: guess - start default action on target owner if active handle at +0xb0 is null (client.dll:0xb08440)
struct ActionHost;

extern void ActionHost_Start(ActionHost* pHost, const char* pszName, int nArg0, int nArg1, int nArg2, int nArg3, float flWeight, const void* pExtra); // src: client.dll:0x091170

struct ActionHost {
    void* m_Slots[22];
    void* m_pActive;

    // src: guess - start named action with default parameters when no active pointer is set
    bool StartIfIdle(int /*nUnused*/, const char* pszName) {
        if (m_pActive == nullptr) {
            ActionHost_Start(this, pszName, 0, 0, -1, -1, -1.0f, nullptr);
        }
        return true;
    }
};

bool ActionHost_StartIfIdle(ActionHost* pHost, int nUnused, const char* pszName) {
    return pHost->StartIfIdle(nUnused, pszName);
}
