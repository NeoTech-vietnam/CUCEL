/* Compile the public platform contract with each real supported compiler. */
#include "Platform_Types.h"

/* These checks must precede every other standard header. Otherwise a later
 * include could hide a missing stdint.h dependency in Platform_Types.h. */
#if !defined(UINT8_MAX) || !defined(UINT16_MAX) || !defined(UINT32_MAX) || !defined(UINT64_MAX) || \
    !defined(INT8_MIN) || !defined(INT8_MAX) || !defined(INT16_MIN) || !defined(INT16_MAX) || \
    !defined(INT32_MIN) || !defined(INT32_MAX) || !defined(INT64_MIN) || !defined(INT64_MAX)
#error "Platform_Types.h must provide the standard fixed-width integer limits"
#endif

#include <inttypes.h>
#include <limits.h>
#include <stdio.h>

#define CHECK_INTEGER_PAIR(SignedType, UnsignedType, Bits, SignedMin, SignedMax, UnsignedMax) \
    _Static_assert(sizeof(SignedType) * CHAR_BIT == (Bits), #SignedType " width"); \
    _Static_assert(sizeof(UnsignedType) * CHAR_BIT == (Bits), #UnsignedType " width"); \
    _Static_assert((SignedType)-1 < 0, #SignedType " signedness"); \
    _Static_assert((UnsignedType)-1 > 0, #UnsignedType " signedness"); \
    _Static_assert((SignedType)(SignedMin) == (SignedMin), #SignedType " minimum"); \
    _Static_assert((SignedType)(SignedMax) == (SignedMax), #SignedType " maximum"); \
    _Static_assert((UnsignedType)-1 == (UnsignedMax), #UnsignedType " maximum")

CHECK_INTEGER_PAIR(sint8, uint8, 8, INT8_MIN, INT8_MAX, UINT8_MAX);
CHECK_INTEGER_PAIR(sint16, uint16, 16, INT16_MIN, INT16_MAX, UINT16_MAX);
CHECK_INTEGER_PAIR(sint32, uint32, 32, INT32_MIN, INT32_MAX, UINT32_MAX);
CHECK_INTEGER_PAIR(sint64, uint64, 64, INT64_MIN, INT64_MAX, UINT64_MAX);

#define CHECK_STANDARD_TYPE(Type, StandardType) \
    _Static_assert(_Generic((Type)0, StandardType: 1, default: 0), \
                   #Type " must match the standard fixed-width type")

CHECK_STANDARD_TYPE(sint8, int8_t);
CHECK_STANDARD_TYPE(uint8, uint8_t);
CHECK_STANDARD_TYPE(sint16, int16_t);
CHECK_STANDARD_TYPE(uint16, uint16_t);
CHECK_STANDARD_TYPE(sint32, int32_t);
CHECK_STANDARD_TYPE(uint32, uint32_t);
CHECK_STANDARD_TYPE(sint64, int64_t);
CHECK_STANDARD_TYPE(uint64, uint64_t);

_Static_assert(sizeof(sint8_least) * CHAR_BIT >= 8, "sint8_least minimum width");
_Static_assert(sizeof(uint8_least) * CHAR_BIT >= 8, "uint8_least minimum width");
_Static_assert(sizeof(sint16_least) * CHAR_BIT >= 16, "sint16_least minimum width");
_Static_assert(sizeof(uint16_least) * CHAR_BIT >= 16, "uint16_least minimum width");
_Static_assert(sizeof(sint32_least) * CHAR_BIT >= 32, "sint32_least minimum width");
_Static_assert(sizeof(uint32_least) * CHAR_BIT >= 32, "uint32_least minimum width");
_Static_assert(_Generic((boolean)0, _Bool: 1, default: 0), "C boolean representation");
_Static_assert(TRUE == 1 && FALSE == 0, "boolean constants");

/* Keep the AUTOSAR arguments uncast: casts here would conceal a mismatch
 * between a native declaration and its standard printf format. */
int PlatformTypes_FormatContract(char *output, size_t capacity,
                                sint32 signed32, uint32 unsigned32,
                                sint64 signed64, uint64 unsigned64)
{
    return snprintf(output, capacity, "%" PRId32 ":%" PRIu32 ":%" PRId64 ":%" PRIu64,
                    signed32, unsigned32, signed64, unsigned64);
}
