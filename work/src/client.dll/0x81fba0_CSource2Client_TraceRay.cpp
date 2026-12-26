#include "source2/client_entities.h"

// src: guess - client.dll:0x81fba0 forwards a copy of the query to the client physics trace.
// The internal trace leaves rcx unused, so its receiver type is inferred.
bool CSource2Client::TraceRay(const Ray_t& ray, const ClientTraceQuery& query, CGameTrace* result)
{
    ClientTraceQuery params = query;
    return TraceRayInternal(ray, params, result);
}
