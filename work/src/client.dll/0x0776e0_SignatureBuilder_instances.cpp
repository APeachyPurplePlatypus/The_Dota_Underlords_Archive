// client.dll: member-less signature builders: each resolves the named parameter types, fills an on-stack array of
// type names / resolved type handles and hands it to the signature constructor FUN_af5110, returning the signature.
// guess: the owning class and the exact parameter types are not recovered; one builder per shipped function.
struct CSignature;
extern const void* FUN_c30720(const void* pTable, const void* pKey); // src: FUN_c30720
extern void FUN_af5110(CSignature* pSig, const void** ppTypes, int nTypes, void* pExtra); // src: FUN_af5110
extern const char g_data_10cd4e0[];
extern const char g_data_10cd510[];
extern const char g_data_10cd548[];
extern const char g_data_10cd588[];
extern const char g_data_10cd5b8[];
extern const char g_data_10cd620[];
extern const char g_data_10cd650[];
extern const char g_data_10cd680[];
extern const char g_data_10cd698[];
extern const char g_data_10cd6c8[];
extern const char g_data_10cd700[];
extern const char g_data_10cd728[];
extern const char g_data_10cd758[];
extern const char g_data_10cd780[];
extern const char g_data_10cd7b8[];
extern const char g_data_10cd7e8[];
extern const char g_data_10cd850[];
extern const char g_data_10cd890[];
extern const char g_data_10cd8b8[];
extern const char g_data_10cd978[];
extern const char g_data_10cd9b8[];
extern const char g_data_10cd9f8[];
extern const char g_data_10cda28[];
extern const char g_data_10cda58[];
extern const char g_data_10cdc58[];
extern const char g_data_10cdfd8[];
extern const char g_data_10ce008[];
extern const char g_data_10ce038[];
extern const char g_data_10ce068[];
extern const char g_data_10ce4f8[];
extern const char g_data_10ce518[];
extern const char g_data_10ce540[];
extern const char g_data_10ce8b0[];
extern const char g_data_10ce900[];
extern const char g_data_10ce920[];
extern const char g_data_10ce940[];
extern const char g_data_10ced88[];
extern const char g_data_10cee18[];
extern const char g_data_10cee70[];
extern const char g_data_10cee98[];
extern const char g_data_10ceed8[];
extern const char g_data_10cef40[];
extern const char g_data_10cef78[];
extern const char g_data_10cefa8[];
extern const char g_data_10cefd0[];
extern const char g_data_10cf028[];
extern const char g_data_10cf050[];
extern const char g_data_10cf080[];
extern const char g_data_10cf0a8[];
extern const char g_data_10cf108[];
extern const char g_data_10cf488[];
extern const char g_data_10cf4b0[];
extern const char g_data_10cfc68[];
extern const char g_data_10cfd08[];
extern const char g_data_10cfd38[];
extern const char g_data_10cfd60[];
extern const char g_data_10dce38[];
extern const char g_data_10dd2f8[];
extern const char g_data_10dd318[];
extern const char g_data_112ec30[];
// src: FUN_0776e0; str "uint32"
CSignature* FUN_0776e0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "uint32", FUN_c30720(g_data_10cdc58, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_093850
CSignature* FUN_093850(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce038, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_093e50
CSignature* FUN_093e50(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cdc58, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_09f680
CSignature* FUN_09f680(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce008, g_data_112ec30), FUN_c30720(g_data_10cdfd8, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_0a0440
CSignature* FUN_0a0440(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce008, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_0c56b0
CSignature* FUN_0c56b0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce540, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_0c71c0
CSignature* FUN_0c71c0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce518, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_0c8050; str "bool"
CSignature* FUN_0c8050(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce038, g_data_112ec30), "bool" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_0ddc60
CSignature* FUN_0ddc60(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce4f8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_0ef070
CSignature* FUN_0ef070(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce940, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_0f5ff0
CSignature* FUN_0f5ff0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ce920, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_0f6040
CSignature* FUN_0f6040(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce920, g_data_112ec30), FUN_c30720(g_data_10ce068, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_0f60b0
CSignature* FUN_0f60b0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce920, g_data_112ec30), FUN_c30720(g_data_10ce008, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_0f6230
CSignature* FUN_0f6230(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce518, g_data_112ec30), FUN_c30720(g_data_10ce518, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_0f63a0
CSignature* FUN_0f63a0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce920, g_data_112ec30), FUN_c30720(g_data_10ce8b0, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_100440; str "uint32"
CSignature* FUN_100440(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "uint32", FUN_c30720(g_data_10ce900, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_100860; str "uint64"
CSignature* FUN_100860(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10ce038, g_data_112ec30), "uint64" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_12f940; str "float"
CSignature* FUN_12f940(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cf108, g_data_112ec30), "float" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_12fdd0
CSignature* FUN_12fdd0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cf028, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_132b50
CSignature* FUN_132b50(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cf0a8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_1337d0; str "float"
CSignature* FUN_1337d0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cf080, g_data_112ec30), "float" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_133f20
CSignature* FUN_133f20(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cf028, g_data_112ec30), FUN_c30720(g_data_10cf050, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_134e40
CSignature* FUN_134e40(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cef78, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_134f30
CSignature* FUN_134f30(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cef40, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_1352d0; str "uint32"
CSignature* FUN_1352d0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "uint32", FUN_c30720(g_data_10ceed8, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_139930; str "int32"
CSignature* FUN_139930(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "int32", FUN_c30720(g_data_10cf028, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_13ac10; str "bool"
CSignature* FUN_13ac10(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cf028, g_data_112ec30), "bool" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_13b4e0
CSignature* FUN_13b4e0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cee98, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_13b530
CSignature* FUN_13b530(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cefd0, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_13b630
CSignature* FUN_13b630(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cefa8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_146250
CSignature* FUN_146250(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cee70, g_data_112ec30), FUN_c30720(g_data_10ce540, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_14cb50
CSignature* FUN_14cb50(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cee18, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_14db30; str "string"
CSignature* FUN_14db30(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "string", FUN_c30720(g_data_10cdc58, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_171cd0
CSignature* FUN_171cd0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cee18, g_data_112ec30), FUN_c30720(g_data_10cf028, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_183ab0
CSignature* FUN_183ab0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10ced88, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_1b8e00
CSignature* FUN_1b8e00(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cf488, g_data_112ec30), FUN_c30720(g_data_10cf028, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_1b9570; str "string"
CSignature* FUN_1b9570(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "string", FUN_c30720(g_data_10cf028, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_1cf860
CSignature* FUN_1cf860(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cf4b0, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_20fc80; str "int32"
CSignature* FUN_20fc80(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "int32", FUN_c30720(g_data_10cfc68, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_231d20
CSignature* FUN_231d20(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cfd60, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_244d90
CSignature* FUN_244d90(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cfd38, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_244e90
CSignature* FUN_244e90(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cfd08, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_6ca430
CSignature* FUN_6ca430(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10dce38, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_93cbe0
CSignature* FUN_93cbe0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10dd2f8, g_data_112ec30), FUN_c30720(g_data_10dd2f8, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_93fba0; str "string"
CSignature* FUN_93fba0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10dd318, g_data_112ec30), "string" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_af50c0
CSignature* FUN_af50c0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd4e0, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2be60
CSignature* FUN_b2be60(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd6c8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2bf00
CSignature* FUN_b2bf00(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd588, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2bf90
CSignature* FUN_b2bf90(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd548, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2c070
CSignature* FUN_b2c070(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd780, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2c0c0
CSignature* FUN_b2c0c0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd650, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2c150
CSignature* FUN_b2c150(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd7b8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2c210; str "string"
CSignature* FUN_b2c210(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd548, g_data_112ec30), "string" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c270
CSignature* FUN_b2c270(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd758, g_data_112ec30), FUN_c30720(g_data_10cd680, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c390; str "int32"
CSignature* FUN_b2c390(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd510, g_data_112ec30), "int32" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c3f0
CSignature* FUN_b2c3f0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd620, g_data_112ec30), FUN_c30720(g_data_10cd728, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c460
CSignature* FUN_b2c460(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd5b8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2c4f0; str "string"
CSignature* FUN_b2c4f0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "string", FUN_c30720(g_data_10cd680, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c550; str "float"
CSignature* FUN_b2c550(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd698, g_data_112ec30), "float" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c5f0; str "bool"
CSignature* FUN_b2c5f0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd620, g_data_112ec30), "bool" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b2c650
CSignature* FUN_b2c650(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd620, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b2c6a0
CSignature* FUN_b2c6a0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd700, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b5a0a0
CSignature* FUN_b5a0a0(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd7e8, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_b5f8d0; str "bool"
CSignature* FUN_b5f8d0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "bool", FUN_c30720(g_data_10cdc58, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b7ee40; str "string"
CSignature* FUN_b7ee40(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd8b8, g_data_112ec30), "string" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b7eea0; str "string"
CSignature* FUN_b7eea0(CSignature* pThis, void* pExtra) {
    const void* types[2] = { "string", FUN_c30720(g_data_10cd850, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_b7ef00; str "string"
CSignature* FUN_b7ef00(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd890, g_data_112ec30), "string" };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_bb2010
CSignature* FUN_bb2010(CSignature* pThis, void* pExtra) {
    const void* types[2] = { FUN_c30720(g_data_10cd9b8, g_data_112ec30), FUN_c30720(g_data_10cd9f8, g_data_112ec30) };
    FUN_af5110(pThis, types, 2, pExtra);
    return pThis;
}
// src: FUN_bb2080
CSignature* FUN_bb2080(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cd978, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_bb3e20
CSignature* FUN_bb3e20(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cda28, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
// src: FUN_bbc520
CSignature* FUN_bbc520(CSignature* pThis, void* pExtra) {
    const void* types[1] = { FUN_c30720(g_data_10cda58, g_data_112ec30) };
    FUN_af5110(pThis, types, 1, pExtra);
    return pThis;
}
