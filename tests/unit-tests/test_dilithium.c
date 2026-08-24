/* AstraShield HRoT - Dilithium Unit Tests */
#include <stdio.h>
#include <string.h>
#include "dilithium.h"

int main(void) {
    uint8_t pk[DILITHIUM_PUBLICKEYBYTES];
    uint8_t sk[DILITHIUM_SECRETKEYBYTES];
    uint8_t sig[DILITHIUM_BYTES];
    size_t siglen;

    const char *msg = "AstraShield test message";
    size_t msglen = strlen(msg);

    printf("[Test] Generating Dilithium keypair...\n");
    if (dilithium_keypair(pk, sk) != 0) {
        printf("[Test] FAILED: Key generation\n");
        return 1;
    }

    printf("[Test] Signing message...\n");
    if (dilithium_sign(sig, &siglen, (uint8_t *)msg, msglen, sk) != 0) {
        printf("[Test] FAILED: Signing\n");
        return 1;
    }

    printf("[Test] Verifying signature...\n");
    if (dilithium_verify(sig, siglen, (uint8_t *)msg, msglen, pk) != 0) {
        printf("[Test] FAILED: Verification\n");
        return 1;
    }

    printf("[Test] Testing signature tampering detection...\n");
    sig[0] ^= 0xFF;  // Tamper with signature
    if (dilithium_verify(sig, siglen, (uint8_t *)msg, msglen, pk) == 0) {
        printf("[Test] FAILED: Tampered signature accepted!\n");
        return 1;
    }

    printf("[Test] All Dilithium tests PASSED\n");
    return 0;
}
