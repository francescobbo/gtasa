/* The cipher of the Aladdin HASP API, 0x403638-0x403b02: optimized compiler output between hand-written
 * assembly. Visual C++ 5 or 6 /O2 through a listing (cl /Fa, then MASM); see GTA.md. Written from the
 * machine code: no source of it is known, all names are ours.
 *
 * A block cipher on two 32-bit halves, 12 rounds, 26 key words, rotations by amounts taken from the data
 * (the shape of RC5-32/12, not RC5 itself). HaspEncodeData / HaspDecodeData (services 3Ch/58h and 3Dh/59h)
 * chain 8-byte blocks by xor (CBC) and steal bytes from the block before a short last block; the first
 * block goes through the dongle (HaspCoreBlock), whose answer seeds the key words.
 *
 * STATUS: HaspCipherDecrypt matches. The other three are drafts with the right behaviour as read from the
 * code, not yet byte-identical (see ./match).
 */
#include <string.h>

typedef unsigned long ULONG;
typedef unsigned char UCHAR;

#define ROTL(x, n) (((x) >> (32 - (n))) | ((x) << (n)))
#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

/* hasp.asm, 0x403b7d; the last two arguments are 0 for a plain block */
extern void HaspCoreBlock(ULONG *block, ULONG *seed, ULONG zero);

// 0x403638 target: _HaspCipherEncrypt
void HaspCipherEncrypt(ULONG *b, ULONG *key)
{
    ULONG *k = key + 2;
    int i;

    b[1] = b[1] + key[0];
    b[0] = b[0] + key[1];
    for (i = 0; i < 12; i++) {
        b[1] = ROTL(b[0] ^ b[1], (b[0] >> 4) & 31) - k[0];
        b[0] = ROTL(b[1] ^ b[0], (b[1] >> 7) & 31) + k[1];
        k += 2;
    }
}

// 0x4036c1 target: _HaspCipherDecrypt
void HaspCipherDecrypt(ULONG *b, ULONG *key)
{
    ULONG *k = key + 24;
    int i;

    for (i = 0; i < 12; i++) {
        b[0] = ROTR(b[0] - k[1], (b[1] >> 7) & 31) ^ b[1];
        b[1] = ROTR(k[0] + b[1], (b[0] >> 4) & 31) ^ b[0];
        k -= 2;
    }
    b[0] -= key[1];
    b[1] -= key[0];
}

// 0x40374c target: _HaspEncodeData
int HaspEncodeData(UCHAR *buf, ULONG len)
{
    ULONG *data;
    ULONG *k;
    ULONG key[26];
    ULONG seed[2];
    ULONG nblocks;
    ULONG i;
    ULONG rem;
    ULONG prev[2];
    ULONG j;

    data = (ULONG *)buf;
    nblocks = (len + 7) >> 3;
    rem = len & 7;
    if (rem == 0)
        rem = 8;
    prev[0] = 0;
    prev[1] = 0;
    for (i = 0; i < nblocks - 1; i++) {
        data[0] ^= prev[0];
        data[1] ^= prev[1];
        if (i == 0) {
            if (nblocks > 2) {
                HaspCoreBlock(data, seed, 0);
                key[0] = seed[0];
                k = key;
                for (j = 0; j < 25; j++) {
                    *(k + 1) = *k + seed[1];
                    k++;
                    key[1] ^= ROTR(seed[0], *(k - 1) & 31); /* sic: always key[1] */
                }
            } else {
                HaspCoreBlock(data, 0, 0);
            }
        } else {
            HaspCipherEncrypt(data, key);
        }
        prev[0] = data[0];
        prev[1] = data[1];
        data += 2;
    }
    for (i = 0; i < rem; i++)
        ((UCHAR *)prev)[i] ^= ((UCHAR *)data)[i];
    if (nblocks > 2) {
        HaspCipherEncrypt(prev, key);
    } else {
        if (nblocks == 1) {
            prev[0] = data[0];
            prev[1] = data[1];
        }
        HaspCoreBlock(prev, 0, 0);
    }
    if (nblocks > 1) {
        for (i = 0; i < rem; i++)
            ((UCHAR *)data)[i] = ((UCHAR *)data)[i - 8];
        data[-2] = prev[0];
        data[-1] = prev[1];
    } else {
        data[0] = prev[0];
        data[1] = prev[1];
    }
    return 0;
}

// 0x403902 target: _HaspDecodeData
int HaspDecodeData(UCHAR *buf, ULONG len)
{
    ULONG *data;
    ULONG *k;
    ULONG key[26];
    ULONG seed[2];
    ULONG nblocks;
    ULONG i;
    ULONG rem;
    ULONG cur[2];
    ULONG prev[2];
    ULONG j;

    data = (ULONG *)buf;
    nblocks = (len + 7) >> 3;
    rem = len & 7;
    if (rem == 0)
        rem = 8;
    prev[1] = 0;
    prev[0] = 0;
    cur[0] = 0;
    cur[1] = 0;
    if (nblocks > 1) {
        for (i = 0; i < nblocks - 2; i++) {
            cur[0] = data[0];
            cur[1] = data[1];
            if (i == 0) {
                HaspCoreBlock(data, seed, 0);
                key[0] = seed[0];
                k = key;
                for (j = 0; j < 25; j++) {
                    *(k + 1) = *k + seed[1];
                    k++;
                    key[1] ^= ROTR(seed[0], *(k - 1) & 31); /* sic: always key[1] */
                }
            } else {
                HaspCipherDecrypt(data, key);
            }
            data[0] ^= prev[0];
            data[1] ^= prev[1];
            prev[0] = cur[0];
            prev[1] = cur[1];
            data += 2;
        }
    }
    prev[0] = 0;
    prev[1] = 0;
    if (rem > 0)
        memcpy(prev, data + 2, rem);
    if (nblocks == 1) {
        HaspCoreBlock(data, 0, 0);
    } else {
        if (nblocks == 2)
            HaspCoreBlock(data, 0, 0);
        else
            HaspCipherDecrypt(data, key);
        if (nblocks > 1) {
            prev[0] ^= data[0];
            prev[1] ^= data[1];
            for (i = 0; i < rem; i++) {
                ((UCHAR *)data)[i] = ((UCHAR *)data)[i + 8];
                ((UCHAR *)data)[i + 8] = ((UCHAR *)prev)[i];
            }
            if (nblocks == 2)
                HaspCoreBlock(data, 0, 0);
            else
                HaspCipherDecrypt(data, key);
        }
    }
    data[0] ^= cur[0];
    data[1] ^= cur[1];
    return 0;
}
