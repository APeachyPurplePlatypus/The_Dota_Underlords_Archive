// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e6480 (206 B)
#include <cstdint>
#include <cstring>

struct NetworkFieldPathIndex_3e6480 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e6480() : m_Value(-1) {}
};

struct AnimQuat_3e6480 {
    float x;
    float y;
    float z;
    float w;
};

class CAnimGraphNetworkedVariables_3e6480 {
public:
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();  virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e6480 nChainIdx); // slot 45 (+0x168)

    void SetQuatVariable(int32_t nCategory, int32_t nIndex, const AnimQuat_3e6480& qValue);

    uint8_t m_aHead[0x80 - 0x08];
    int32_t m_nCount80;        // +0x80
    uint32_t m_nReserved84;    // +0x84
    AnimQuat_3e6480* m_pData80;// +0x88
    uint8_t m_aMid[0x110 - 0x90];
    int32_t m_nCount110;       // +0x110
    uint32_t m_nReserved114;   // +0x114
    AnimQuat_3e6480* m_pData110;// +0x118
};

void CAnimGraphNetworkedVariables_3e6480::SetQuatVariable(int32_t nCategory, int32_t nIndex, const AnimQuat_3e6480& qValue) {
    switch (nCategory) {
    case 0:
        if (std::memcmp(&m_pData80[nIndex], &qValue, sizeof(AnimQuat_3e6480)) != 0) {
            NetworkStateChanged(0x80, nIndex, NetworkFieldPathIndex_3e6480());
            m_pData80[nIndex] = qValue;
        }
        break;
    case 1:
        if (std::memcmp(&m_pData110[nIndex], &qValue, sizeof(AnimQuat_3e6480)) != 0) {
            NetworkStateChanged(0x110, nIndex, NetworkFieldPathIndex_3e6480());
            m_pData110[nIndex] = qValue;
        }
        break;
    }
}
