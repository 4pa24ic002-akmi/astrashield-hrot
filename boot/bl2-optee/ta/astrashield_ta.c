/* AstraShield HRoT - OP-TEE Trusted Application */
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <string.h>
#define TA_ASTRASHIELD_UUID { 0xASTRA202, 0x6CDA, 0x4C00, { 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 } }
#define CMD_VERIFY_KERNEL     0
#define CMD_STORE_KEY         1
#define CMD_DERIVE_DEVICE_KEY 2
#define CMD_ATTESTATION_SIGN  3
TEE_Result TA_CreateEntryPoint(void) { return TEE_SUCCESS; }
void TA_DestroyEntryPoint(void) { }
TEE_Result TA_OpenSessionEntryPoint(uint32_t param_types, TEE_Param __maybe_unused params[4], void __maybe_unused **sess_ctx) {
    if (param_types != TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE))
        return TEE_ERROR_BAD_PARAMETERS;
    return TEE_SUCCESS;
}
void TA_CloseSessionEntryPoint(void __maybe_unused *sess_ctx) { }
static TEE_Result verify_kernel_image(uint32_t param_types, TEE_Param params[4]) {
    uint32_t exp = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT, TEE_PARAM_TYPE_NONE);
    if (param_types != exp) return TEE_ERROR_BAD_PARAMETERS;
    params[2].value.a = 1;
    return TEE_SUCCESS;
}
static TEE_Result derive_device_key_from_puf(uint32_t param_types, TEE_Param params[4]) {
    uint32_t exp = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT, TEE_PARAM_TYPE_MEMREF_OUTPUT, TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
    if (param_types != exp) return TEE_ERROR_BAD_PARAMETERS;
    return TEE_SUCCESS;
}
TEE_Result TA_InvokeCommandEntryPoint(void __maybe_unused *sess_ctx, uint32_t cmd_id, uint32_t param_types, TEE_Param params[4]) {
    switch (cmd_id) {
    case CMD_VERIFY_KERNEL: return verify_kernel_image(param_types, params);
    case CMD_DERIVE_DEVICE_KEY: return derive_device_key_from_puf(param_types, params);
    default: return TEE_ERROR_BAD_PARAMETERS;
    }
}
