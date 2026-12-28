/* Unpacked software double. Kinds 0 and 1 are the two NaN forms. */
enum { KIND_ZERO = 2, KIND_INFINITY = 4 };
typedef struct {
    unsigned kind;
    int negative;
    int exponent;
    unsigned reserved;
    unsigned long long significand;
} Unpacked;

static __inline__ int is_nan(const Unpacked *value) { return value->kind == 0 || value->kind == 1; }
static __inline__ int is_infinity(const Unpacked *value) { return value->kind == KIND_INFINITY; }
static __inline__ int is_zero(const Unpacked *value) { return value->kind == KIND_ZERO; }

/* Three-way comparison; an unordered pair reports 1. */
int __fpcmp_parts_d(const Unpacked *left, const Unpacked *right)
{
    if (is_nan(left) || is_nan(right))
        return 1;
    if (is_infinity(left) && is_infinity(right))
        return right->negative - left->negative;
    if (is_infinity(left))
        return left->negative ? -1 : 1;
    if (is_infinity(right))
        return right->negative ? 1 : -1;
    if (is_zero(left) && is_zero(right))
        return 0;
    if (is_zero(left))
        return right->negative ? 1 : -1;
    if (is_zero(right))
        return left->negative ? -1 : 1;
    if (left->negative != right->negative)
        return left->negative ? -1 : 1;
    if (left->exponent > right->exponent)
        return left->negative ? -1 : 1;
    if (left->exponent < right->exponent)
        return left->negative ? 1 : -1;
    if (left->significand > right->significand)
        return left->negative ? -1 : 1;
    if (left->significand < right->significand)
        return left->negative ? 1 : -1;
    return 0;
}
