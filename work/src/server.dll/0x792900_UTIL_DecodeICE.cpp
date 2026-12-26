// src: str "UTIL_ReadEncryptedKVFile(%s)" in the only caller (server.dll:0x792a32, reads "%s.ctx" and decodes it);
//      the body is the public Source SDK UTIL_DecodeICE (game/shared util code): ICE-decrypt a buffer in place,
//      block by block, through a stack scratch buffer. server.dll:0x792900 (254 B).
// IceKey: Source 2 mathlib/icekey.cpp (matched at server.dll:0xb982d0 ctor, 0xb98a20 set, 0xb983a0 decrypt);
//      blockSize (server.dll:0x129ca0, returns 8) and ~IceKey (server.dll:0xb98350) are out of line.
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IceSubkey {
public:
    unsigned long val[3];
};

class IceKey {
public:
    IceKey(int n);
    ~IceKey();

    void set(const unsigned char* key);
    void decrypt(const unsigned char* ciphertext, unsigned char* plaintext) const;
    int blockSize() const;

private:
    int _size;
    int _rounds;
    IceSubkey* _keysched;
};
static_assert(sizeof(IceKey) == 16, "IceKey size");

// src: public/tier0/basetypes.h
#define PAD_NUMBER(number, boundary) \
    (((number) + ((boundary) - 1)) / (boundary)) * (boundary)

// src: public/tier0/platform.h stackalloc (16-byte aligned _alloca; shipped form reserves one extra 16-byte slot)
#define stackalloc(_size) \
    ((void*)((reinterpret_cast<uintptr_t>(_alloca(((_size) + 0x1f) & ~static_cast<size_t>(0x0f))) + 0x10) & ~static_cast<uintptr_t>(0x0f)))

void UTIL_DecodeICE(unsigned char* buffer, int size, const unsigned char* key) {
    if (!key) {
        return;
    }

    IceKey ice(0); // level 0 = 64-bit key
    ice.set(key);

    int blockSize = ice.blockSize();

    unsigned char* temp = (unsigned char*)stackalloc(PAD_NUMBER(size, blockSize));
    unsigned char* p1 = buffer;
    unsigned char* p2 = temp;

    // decrypt data in 8 byte blocks
    int bytesLeft = size;
    while (bytesLeft >= blockSize) {
        ice.decrypt(p1, p2);
        bytesLeft -= blockSize;
        p1 += blockSize;
        p2 += blockSize;
    }

    // copy decrypted data back to original buffer
    memcpy(buffer, temp, size - bytesLeft);
}
