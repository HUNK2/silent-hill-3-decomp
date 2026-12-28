/* Vector unit projection. Load the transform once for a group of
 * aligned points, then divide homogeneous XYZ by W and format the
 * coordinates. The transform stays resident in VU0 until changed. */
static __inline__ void sh3_gproject_load(const void *matrix)
{
    __asm__ volatile ("lqc2 $vf4,0(%0)\n\tlqc2 $vf5,16(%0)\n\t"
                      "lqc2 $vf6,32(%0)\n\tlqc2 $vf7,48(%0)"
                      : : "r" (matrix) : "memory");
}

static __inline__ void sh3_gproject_point(void *dst, const void *src, int integer_depth)
{
    __asm__ volatile ("lqc2 $vf8,0(%0)\n\tvmulax.xyzw ACC,$vf4,$vf8x\n\t"
                      "vmadday.xyzw ACC,$vf5,$vf8y\n\tvmaddaz.xyzw ACC,$vf6,$vf8z\n\t"
                      "vmaddw.xyzw $vf9,$vf7,$vf8w\n\tvdiv Q,$vf0w,$vf9w\n\t"
                      "vwaitq\n\tvmulq.xyz $vf9,$vf9,Q\n\tvftoi4.xyzw $vf10,$vf9"
                      : : "r" (src) : "memory");
    if (integer_depth)
        __asm__ volatile ("vftoi0.zw $vf10,$vf9");
    __asm__ volatile ("sqc2 $vf10,0(%0)" : : "r" (dst) : "memory");
}
