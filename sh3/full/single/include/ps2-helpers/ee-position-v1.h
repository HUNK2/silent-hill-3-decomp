/* Transfer XYZ from one aligned quadword to three consecutive floats.
 * The destination must be 8-byte aligned. A trailing W remains untouched.
 */
static inline void sh3_position_copy(void *dst, const void *src)
{
    asm {
        lq t7, 0(src)
        sd t7, 0(dst)
        pcpyud t7, t7, zero
        sw t7, 8(dst)
    }
}

/* Copy four aligned matrix rows in two pairs, also returning the
 * translation row through a separate aligned output. */
static inline void sh3_position_copy_transform(void *dst, const void *src, void *position)
{
    asm {
        lq t6, 0(src)
        lq t7, 16(src)
        sq t6, 0(dst)
        sq t7, 16(dst)
        lq t6, 32(src)
        lq t7, 48(src)
        sq t6, 32(dst)
        sq t7, 48(dst)
        sq t7, 0(position)
    }
}
