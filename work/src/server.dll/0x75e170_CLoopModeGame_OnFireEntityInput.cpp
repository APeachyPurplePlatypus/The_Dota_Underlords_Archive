// src: proto (ToolEvent_FireEntityInput in work/protos/gametoolevents.proto);
//      guess - CLoopModeGame::OnFireEntityInput handles ToolEvent_FireEntityInput on server,
//              resolving the entity handle and dispatching CEntityInstance::AcceptInput (0xb17a60)

#include <string>
#include "../../include/source2/variant.h"
#include "include/w174_dac_entity_lookup.h"

void EntityAcceptInput(CEntityInstance* pEntity, const char* pszInputName, CEntityInstance* pActivator,
                       CEntityInstance* pCaller, CVariant* pValue, int nOutputID);

struct ProtoArenaStringPtr {
    std::string* ptr_;
    const std::string& Get() const { return *ptr_; }
};

class ToolEvent_FireEntityInput {
public:
    virtual ~ToolEvent_FireEntityInput();

    const std::string& input_name() const { return input_name_.Get(); }
    const std::string& input_param() const { return input_param_.Get(); }
    int32_t ehandle() const { return ehandle_; }
    bool clientsideentity() const { return clientsideentity_; }

private:
    void* _internal_metadata_;
    uint32_t _has_bits_[1];
    mutable int _cached_size_;
    ProtoArenaStringPtr input_name_;
    ProtoArenaStringPtr input_param_;
    int32_t ehandle_;
    bool clientsideentity_;
};
static_assert(sizeof(ToolEvent_FireEntityInput) == 0x30, "ToolEvent_FireEntityInput size");

class CToolGameEventHandler {
public:
    void OnFireEntityInput(const ToolEvent_FireEntityInput& msg);
};

void CToolGameEventHandler::OnFireEntityInput(const ToolEvent_FireEntityInput& msg) {
    if (msg.clientsideentity())
        return;

    CBaseHandle hEnt(static_cast<uint32_t>(msg.ehandle()));
    CBaseEntity* pEnt = EntityFromHandle(hEnt);
    if (!pEnt)
        return;

    CVariant var(msg.input_param().c_str());
    EntityAcceptInput(pEnt, msg.input_name().c_str(), pEnt, pEnt, &var, -1);
}
