/* ML-KEM-768 of mlkem-native, built as one unit with the names of the package. The
 * random bytes come from randombytes() in random.c, the system's generator. */

#define MLK_CONFIG_PARAMETER_SET 768
#define MLK_CONFIG_NAMESPACE_PREFIX hkl_pq_mlkem
#define MLK_CONFIG_FILE "mlkem/mlkem_native_config.h"

#include "mlkem/mlkem_native.c"

#include "pq.h"

int hkl_mlkem768_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return hkl_pq_mlkem_keypair(public_key, secret_key);
}

int hkl_mlkem768_encapsulate(uint8_t *ciphertext, uint8_t *shared, const uint8_t *public_key) {
    return hkl_pq_mlkem_enc(ciphertext, shared, public_key);
}

int hkl_mlkem768_decapsulate(uint8_t *shared, const uint8_t *ciphertext, const uint8_t *secret_key) {
    return hkl_pq_mlkem_dec(shared, ciphertext, secret_key);
}
