// src: RTTI CEconItemSchema
// server.dll RVA 0x9bb3a0 (83 bytes)

class CSchemaProtoBufMessage;
class CEconItemSchema;

// FUN_9a7e10: parse a schema message body out of a buffer against this schema
CSchemaProtoBufMessage *FUN_9a7e10(CSchemaProtoBufMessage *pMessage, void *pBuffer, CEconItemSchema *pSchema, int nFlags);

// FUN_9acba0: post-parse fixup of the message against its owning schema
void FUN_9acba0(CSchemaProtoBufMessage *pMessage, CEconItemSchema *pSchema, int nFlags);

class CEconItemSchema
{
public:
    // vftable slots 0-62: schema base interface entry points (not called here)
    virtual void SchemaVirt000(); virtual void SchemaVirt001(); virtual void SchemaVirt002(); virtual void SchemaVirt003();
    virtual void SchemaVirt004(); virtual void SchemaVirt005(); virtual void SchemaVirt006(); virtual void SchemaVirt007();
    virtual void SchemaVirt008(); virtual void SchemaVirt009(); virtual void SchemaVirt010(); virtual void SchemaVirt011();
    virtual void SchemaVirt012(); virtual void SchemaVirt013(); virtual void SchemaVirt014(); virtual void SchemaVirt015();
    virtual void SchemaVirt016(); virtual void SchemaVirt017(); virtual void SchemaVirt018(); virtual void SchemaVirt019();
    virtual void SchemaVirt020(); virtual void SchemaVirt021(); virtual void SchemaVirt022(); virtual void SchemaVirt023();
    virtual void SchemaVirt024(); virtual void SchemaVirt025(); virtual void SchemaVirt026(); virtual void SchemaVirt027();
    virtual void SchemaVirt028(); virtual void SchemaVirt029(); virtual void SchemaVirt030(); virtual void SchemaVirt031();
    virtual void SchemaVirt032(); virtual void SchemaVirt033(); virtual void SchemaVirt034(); virtual void SchemaVirt035();
    virtual void SchemaVirt036(); virtual void SchemaVirt037(); virtual void SchemaVirt038(); virtual void SchemaVirt039();
    virtual void SchemaVirt040(); virtual void SchemaVirt041(); virtual void SchemaVirt042(); virtual void SchemaVirt043();
    virtual void SchemaVirt044(); virtual void SchemaVirt045(); virtual void SchemaVirt046(); virtual void SchemaVirt047();
    virtual void SchemaVirt048(); virtual void SchemaVirt049(); virtual void SchemaVirt050(); virtual void SchemaVirt051();
    virtual void SchemaVirt052(); virtual void SchemaVirt053(); virtual void SchemaVirt054(); virtual void SchemaVirt055();
    virtual void SchemaVirt056(); virtual void SchemaVirt057(); virtual void SchemaVirt058(); virtual void SchemaVirt059();
    virtual void SchemaVirt060(); virtual void SchemaVirt061(); virtual void SchemaVirt062();

    // vftable slot 63 -> [vtbl+0x1F8]: allocate a fresh schema message object
    virtual CSchemaProtoBufMessage *CreateSchemaMessage();

    // 0x9bb3a0: create a schema message and fill it from a serialized buffer
    CSchemaProtoBufMessage *CreateSchemaMessageFromBuffer(void *pBuffer);
};

// Defined out-of-class so /Gy emits it as a standalone comdat even unreferenced
// (in-class bodies are implicitly inline and get discarded when unused).
CSchemaProtoBufMessage *CEconItemSchema::CreateSchemaMessageFromBuffer(void *pBuffer)
{
    CSchemaProtoBufMessage *pMessage = CreateSchemaMessage();
    FUN_9a7e10(pMessage, pBuffer, this, 0);
    FUN_9acba0(pMessage, this, 0);
    return pMessage;
}
