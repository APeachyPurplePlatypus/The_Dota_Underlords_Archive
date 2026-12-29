#pragma once
// Include after the CRecipientFilter definition from server_recipient_filter.h or server_broadcast_recipient_filter.h.
// The clients that may see a place. src: RTTI .?AVCPVSFilter@@ (vtable server.dll:0xef9dd0)
class CPVSFilter : public CRecipientFilter {
public:
    explicit CPVSFilter(const Vector& vecOrigin); // src: server.dll:0x7a8d90
    ~CPVSFilter() override {}
};
