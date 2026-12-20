/* What the hkl package crypto binds: Monocypher with its Ed25519 and SHA-512 part,
 * SHA-256, ML-KEM-768 and ML-DSA-65 (pq.h), and random bytes from the system.
 * `hklc bind c/crypto.h` makes the raw
 * layer of it. */

#ifndef HKL_CRYPTO_H
#define HKL_CRYPTO_H

#include <stddef.h>
#include <stdint.h>

#include "monocypher.h"
#include "monocypher-ed25519.h"
#include "sha256.h"
#include "pq.h"

/* Fills `out` with `size` random bytes from the system. 0 if it did, -1 if the
 * system could not give them. */
int hkl_crypto_random(uint8_t *out, size_t size);

#endif
