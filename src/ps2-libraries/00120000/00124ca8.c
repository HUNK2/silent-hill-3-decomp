/* Aggregate fields and helper return type are provisional. */
typedef struct { int a, b, c; long long d; } S;
extern int softfloat_pack_double(S *);
int __make_dp(int a, int b, int c, long long d)
{
    S s = { a, b, c, d };
    return softfloat_pack_double(&s);
}
