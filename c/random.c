/* Random bytes from the system, for keys, nonces and salts.
 *
 * Windows: BCryptGenRandom with the system's preferred generator.
 * Linux: getrandom, which waits only until the system's generator is seeded.
 * macOS: arc4random_buf, which cannot fail.
 *
 * Part of the hkl package crypto, under its MIT license. */

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt")

int hkl_crypto_random(uint8_t *out, size_t size) {
    while (size > 0) {
        ULONG piece = size > 0x40000000u ? 0x40000000u : (ULONG)size;
        if (BCryptGenRandom(NULL, out, piece, BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
            return -1;
        }
        out += piece;
        size -= piece;
    }
    return 0;
}

#elif defined(__APPLE__)
#include <stdlib.h>

int hkl_crypto_random(uint8_t *out, size_t size) {
    arc4random_buf(out, size);
    return 0;
}

#else
#include <errno.h>
#include <sys/random.h>

int hkl_crypto_random(uint8_t *out, size_t size) {
    while (size > 0) {
        ssize_t got = getrandom(out, size, 0);
        if (got < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        out += got;
        size -= (size_t)got;
    }
    return 0;
}
#endif

int hkl_crypto_random(uint8_t *out, size_t size);

/* What mlkem-native and mldsa-native call for their random bytes. */
int randombytes(uint8_t *out, size_t size) {
    return hkl_crypto_random(out, size);
}
