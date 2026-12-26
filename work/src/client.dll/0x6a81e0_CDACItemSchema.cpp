// src: RTTI CDACItemSchema, virtual destructor slot 58 in server.dll and client.dll.
#define CLIENT_DLL
#include "source2/dac_item_schema.h"

CDACItemSchema::~CDACItemSchema()
{
    DeleteDefaultItemDefinition();
    PurgeItemDefinitions();
}
