/* ML-DSA-65 of mldsa-native, built as one unit with the names of the package. The
 * random bytes come from randombytes() in random.c, the system's generator. */

#define MLD_CONFIG_PARAMETER_SET 65
#define MLD_CONFIG_NAMESPACE_PREFIX hkl_pq_mldsa
#define MLD_CONFIG_FILE "mldsa/mldsa_native_config.h"

#include "mldsa/mldsa_native.c"

#include "pq.h"

int hkl_mldsa65_keypair(uint8_t *public_key, uint8_t *secret_key) {
    return hkl_pq_mldsa_keypair(public_key, secret_key);
}

int hkl_mldsa65_sign(uint8_t *signature, const uint8_t *message, size_t message_size, const uint8_t *context, size_t context_size, const uint8_t *secret_key) {
    return hkl_pq_mldsa_signature(signature, message, message_size, context, context_size, secret_key);
}

int hkl_mldsa65_verify(const uint8_t *signature, const uint8_t *message, size_t message_size, const uint8_t *context, size_t context_size, const uint8_t *public_key) {
    return hkl_pq_mldsa_verify(signature, message, message_size, context, context_size, public_key);
}
