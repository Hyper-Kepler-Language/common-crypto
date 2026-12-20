/* Post-quantum algorithms of the hkl package crypto: ML-KEM-768 (FIPS 203) from
 * mlkem-native and ML-DSA-65 (FIPS 204) from mldsa-native, both of the
 * pq-code-package, with fixed names for `hklc bind`. Each function gives 0 when it
 * worked. */

#ifndef HKL_PQ_H
#define HKL_PQ_H

#include <stddef.h>
#include <stdint.h>

#define HKL_MLKEM768_PUBLIC_KEY_BYTES 1184
#define HKL_MLKEM768_SECRET_KEY_BYTES 2400
#define HKL_MLKEM768_CIPHERTEXT_BYTES 1088
#define HKL_MLKEM768_SHARED_BYTES 32

#define HKL_MLDSA65_PUBLIC_KEY_BYTES 1952
#define HKL_MLDSA65_SECRET_KEY_BYTES 4032
#define HKL_MLDSA65_SIGNATURE_BYTES 3309

int hkl_mlkem768_keypair(uint8_t *public_key, uint8_t *secret_key);
int hkl_mlkem768_encapsulate(uint8_t *ciphertext, uint8_t *shared, const uint8_t *public_key);
int hkl_mlkem768_decapsulate(uint8_t *shared, const uint8_t *ciphertext, const uint8_t *secret_key);

int hkl_mldsa65_keypair(uint8_t *public_key, uint8_t *secret_key);
int hkl_mldsa65_sign(uint8_t *signature, const uint8_t *message, size_t message_size, const uint8_t *context, size_t context_size, const uint8_t *secret_key);
int hkl_mldsa65_verify(const uint8_t *signature, const uint8_t *message, size_t message_size, const uint8_t *context, size_t context_size, const uint8_t *public_key);

#endif
