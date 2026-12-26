// FUN_093560 (server.dll): file-scope object with a packed 64-bit bitfield word; its
// constructor sets two flag bits, clears a 23-bit field, then calls its init routine.
// src: FUN_093560
class CPackedState {
public:
    CPackedState() {
        m_bFlagA = true;
        m_bFlagC = true;
        m_nField = 0;
        Init();
    }
    ~CPackedState();
    void Init();
    unsigned long long m_bFlagA : 1;
    unsigned long long m_bFlagB : 1;
    unsigned long long m_bFlagC : 1;
    unsigned long long m_nField : 23;
    unsigned long long m_nRest : 38;
};
static CPackedState g_State;
