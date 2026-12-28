/* The callee operates on 64-bit floating-point bit patterns. */
extern double __ieee754_asin(double);
double asin(double x) { return __ieee754_asin(x); }
