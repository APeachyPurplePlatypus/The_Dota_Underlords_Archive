// src: RTTI (.?AVCPhysConstraint@@ in server.dll:0x8a30b0, 53 B); datamap InputBreak (server.dll:0x8a37b0);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysConstraint::InputBreak.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_phys_constraint.h"

class CPhysConstraintBreakInput : public CPhysConstraint {
public:
    void OnBreak(IPhysConstraintHandle* pHandle); // src: server.dll:0x8a2c40
    void InputBreak(inputdata_t& inputdata);
};

// server.dll:0x8a30b0 (53 B)
void CPhysConstraintBreakInput::InputBreak(inputdata_t& inputdata) {
    (void)inputdata;
    if (m_pConstraint) {
        m_pConstraint->Deactivate();
    }
    OnBreak(m_pConstraint);
}
