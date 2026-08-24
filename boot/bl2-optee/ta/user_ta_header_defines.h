#ifndef USER_TA_HEADER_DEFINES_H
#define USER_TA_HEADER_DEFINES_H
#include <tee_internal_api.h>
#define TA_UUID { 0xASTRA202, 0x6CDA, 0x4C00, { 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 } }
#define TA_FLAGS (TA_FLAG_MULTI_SESSION | TA_FLAG_EXEC_DDR)
#define TA_STACK_SIZE (64 * 1024)
#define TA_DATA_SIZE (256 * 1024)
#define TA_CURRENT_TA_EXT_PROPERTIES     { "gp.ta.description", USER_TA_PROP_TYPE_STRING, "AstraShield HRoT Trusted Application" },     { "gp.ta.version", USER_TA_PROP_TYPE_U32, &(const uint32_t){ 0x00010000 } }
#endif
