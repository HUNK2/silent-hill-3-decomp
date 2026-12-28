/* SH3_RODATA 0x003bafa0 */
extern void (*D_0034950c)(int);
extern double __fixunsdfdi(double);
extern double softfloat_multiply_double(double, double);
extern int softfloat_compare_double(double, double);
extern int kernel_double_to_int(double);
extern void kprintf(const char *, ...);

void kernel_print_float(double number)
{
    int scale = 0;
    if (number < 0.0) {
        number = -number;
        D_0034950c('-');
    }
    if (number < 0.1) {
        while (softfloat_compare_double(number, 0.1) < 0) {
            --scale;
            number *= 10.0;
        }
    } else if (number >= 1.0) {
        while (softfloat_compare_double(number, 1.0) >= 0) {
            ++scale;
            number /= 10.0;
        }
    }
    {
        int digits = kernel_double_to_int(__fixunsdfdi(softfloat_multiply_double(number, 1000000.0)));
        kprintf("0.%d", digits);
    }
    if (scale >= 0)
        kprintf("e+%d", scale);
    else
        kprintf("e%d", scale);
}





