# common-crypto

Cryptography for [hkl](https://github.com/Hyper-Kepler-Language/hkl): hashes, message
authentication, encryption, key exchange, signatures, password hashing and random
bytes, as a safe layer over [Monocypher](https://monocypher.org) 4.0.3, a small
audited C library, and a public-domain SHA-256; and post-quantum key exchange and
signatures, ML-KEM-768 (FIPS 203) and ML-DSA-65 (FIPS 204), from
[mlkem-native](https://github.com/pq-code-package/mlkem-native) and
[mldsa-native](https://github.com/pq-code-package/mldsa-native) 2.1.0. They are built with the package from
their sources in `c/`, so nothing has to be installed. No algorithm is written anew
here.

```hkl
import std::list;
import crypto;

List<uint8>!CryptoError lock(ref uint8[32] key, ref uint8[] text) {
    return encrypt(ref key, ref text);
}
```

## Using it

In the `hkl.toml` of your program:

```toml
[dependencies]
crypto = { git = "https://github.com/Hyper-Kepler-Language/common-crypto", version = "0.1" }
```

or `hklc import crypto`. It is also in the
[packages](https://github.com/Hyper-Kepler-Language/packages) repository.

## What it has

`import crypto;` gives the safe layer (`lib.hkl`). Keys, nonces, hashes and
signatures are arrays of a fixed size (`uint8[32]`); data is any `uint8[]`.

| Need | Functions |
|---|---|
| Random bytes from the system | `fill_random`, `random_bytes`, `random_key` |
| Hashes | `sha256`, `sha512`, `blake2b`; `Sha256`, `Sha512`, `Blake2b` with `update` and `finish` for data in pieces |
| Message authentication | `hmac_sha256`, `hmac_sha512`, `blake2b_keyed` |
| Keys from a key | `hkdf_sha512` |
| Keys from a password | `argon2id`, with `PasswordCost` and `recommended_password_cost()` (64 MiB, 3 passes) |
| Encryption with a shared key | `encrypt` / `decrypt` (XChaCha20-Poly1305, random nonce put in front), `encrypt_with_nonce` / `decrypt_with_nonce` (with associated data) |
| Key exchange | `x25519_public_key`, `x25519_shared` |
| Signatures | `ed25519_keys`, `ed25519_sign`, `ed25519_verify` |
| Post-quantum key exchange | `mlkem768_keys`, `mlkem768_encapsulate`, `mlkem768_decapsulate` (ML-KEM-768) |
| Post-quantum signatures | `mldsa65_keys`, `mldsa65_sign`, `mldsa65_verify` (ML-DSA-65, with a context) |
| Secrets | `equal_in_constant_time`, `wipe` |

A failure is a `CryptoError`: `NoRandomBytes`, `NotAuthentic` (what was decrypted was
changed, or made with another key), `WrongSize`.

Some rules that the functions cannot check for you:

- Compare MACs and password hashes with `equal_in_constant_time`, never `==`.
- A nonce of `encrypt_with_nonce` must never be used twice with one key. `encrypt`
  takes a random one of 24 bytes each time, which is safe for any number of messages.
- `x25519_shared` is not a key yet: hash it together with both public keys.
- Use the post-quantum algorithms together with their classical counterparts
  (X25519 with ML-KEM-768, Ed25519 with ML-DSA-65), so that the result holds as long
  as either does. ML-KEM rejects implicitly: a changed ciphertext gives another
  secret, not an error.
- `argon2id` needs a random salt of at least 8 bytes (16 is usual); keep it next to
  the hash.

`import crypto::raw;` gives every declaration of Monocypher and the SHA-256, called in
`unsafe`.

## Sources

- `c/monocypher.c`, `c/monocypher.h`, `c/monocypher-ed25519.c`,
  `c/monocypher-ed25519.h`: Monocypher 4.0.3, unchanged.
- `c/sha256.c`, `c/sha256.h`: Brad Conte's public-domain SHA-256
  (github.com/B-Con/crypto-algorithms). Its types `BYTE` and `WORD` are renamed
  `SHA256_BYTE` and `SHA256_WORD`, which clash with no system header.
- `c/mlkem/` and `c/mldsa/`: mlkem-native and mldsa-native 2.1.0, the portable C of
  their `mlkem/` and `mldsa/` folders, unchanged (without the assembly backends).
  Before they were taken, their known-answer tests were built and their output
  checked against the SHA-256 in their `META.yml`: ML-KEM-768 `8cff4255…a4c844`,
  ML-DSA-65 `2ff0ddcd…98ae5`. `c/pq_mlkem.c` and `c/pq_mldsa.c` configure them
  (ML-KEM-768, ML-DSA-65, the prefixes `hkl_pq_mlkem` and `hkl_pq_mldsa`) and give
  the fixed names of `c/pq.h`.
- `c/random.c`: random bytes from the system: BCryptGenRandom on Windows, getrandom
  on Linux, arc4random_buf on macOS.
- `c/crypto.h` brings them together for `hklc bind`.

The tests (`crypto_test.hkl`, `hklc test`) check every algorithm against the test
vectors of its standard: FIPS 180-4, RFC 7693, RFC 4231, RFC 7748 and RFC 8032.

## Systems

The raw layer is made for each system by `hklc bind` on that system, in the
repository's directory:

```
hklc bind c/crypto.h -o . --target x86_64-linux-gnu --name crypto --check
```

with `x86_64-pc-windows-msvc`, `x86_64-linux-gnu` or `aarch64-linux-gnu`. CI makes
each one again on its system and fails when it differs from the one here.

## Example

```
cd examples/secrets
hklc run main.hkl
```

## License

The hkl code and `c/random.c` are MIT (see `LICENSE`). mlkem-native and
mldsa-native are under Apache-2.0, ISC or MIT, as you choose (`c/mlkem/LICENSE`,
`c/mldsa/LICENSE`). Monocypher is under CC0 or the
2-clause BSD license, as you choose (`c/LICENCE-monocypher.md`). The SHA-256 is in the
public domain.
