/* Screen and clipping transforms, each four aligned columns. Keep both
 * matrices resident while a group of points is processed on VU0. */
static inline void sh3_screen_load(const void *screen, const void *clip)
{
    asm {
        lqc2 vf24, 0(screen)
        lqc2 vf25, 16(screen)
        lqc2 vf26, 32(screen)
        lqc2 vf27, 48(screen)
        lqc2 vf28, 0(clip)
        lqc2 vf29, 16(clip)
        lqc2 vf30, 32(clip)
        lqc2 vf31, 48(clip)
    }
}

/* Take the input XYZ as a point with W=1. Update the clip history,
 * retain homogeneous screen coordinates in vf5 and compute Q=1/W.
 * Consume these results before the next point or another VU operation. */
static inline void sh3_screen_point(const void *position)
{
    asm {
        lqc2 vf4, 0(position)
        vmulax.xyzw ACC, vf28, vf4
        vmadday.xyzw ACC, vf29, vf4
        vmaddaz.xyzw ACC, vf30, vf4
        vmaddw.xyzw vf7, vf31, vf0
        vclipw.xyz vf7, vf7
        vmulax.xyzw ACC, vf24, vf4
        vmadday.xyzw ACC, vf25, vf4
        vmaddaz.xyzw ACC, vf26, vf4
        vmaddw.xyzw vf5, vf27, vf0
        vdiv Q, vf0w, vf5w
        vwaitq
    }
}

static inline unsigned sh3_screen_flags(void)
{
    unsigned clip;
    asm {
        cfc2 clip, vi18
    }
    return clip;
}

/* Transform the loaded point to fixed-point XYZ. The fourth lane
 * is only defined if initialized here or given a marker before use. */
static inline void sh3_screen_fixed(int clear_w)
{
    asm {
        vmulq.xyz vf5, vf5, Q
        vftoi4.xyz vf6, vf5
    }
    if (clear_w) {
        asm {
            vsubw.w vf6, vf0, vf0
        }
    }
}

/* A texture vector may be read before projection. Consume it after
 * sh3_screen_point and before the next update of Q or vf3. */
static inline void sh3_screen_uv(const void *uv)
{
    asm {
        lqc2 vf3, 0(uv)
    }
}

static inline void sh3_screen_stq(void *out)
{
    asm {
        vmulq.xy vf3, vf3, Q
        vaddq.z vf3, vf0, Q
        sqc2 vf3, 0(out)
    }
}

/* Place a clipping marker in the fourth lane through VI1. */
static inline void sh3_screen_mark(int marker)
{
    asm {
        ctc2 marker, vi1
        vmfir.w vf6, vi1
    }
}

static inline void sh3_screen_store(void *out)
{
    asm {
        sqc2 vf6, 0(out)
    }
}

static inline float sh3_screen_q(void)
{
    unsigned bits;
    float result;
    asm {
        vaddq.x vf1, vf0, Q
        qmfc2 bits, vf1
        mtc1 bits, result
    }
    return result;
}
