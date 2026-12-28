/* effect/noise_filter: 0x0029fa60 to 0x002a0980. The grouping is likely. */

#include "ps2-helpers/ee-blend-bytes-v1.h"
#include "ps2-helpers/ee-subtract-bytes-v1.h"
#include "game/effect/noise_filter.h"
#include "game/texture/texture_particle_draw.h"

typedef struct Noise Noise;
typedef union Block Block;

/* Provisional global layout inferred from the fixed addresses. */
typedef struct {
    int sample_count;
    unsigned seed;
    unsigned random_maximum;
    float offset, scale;
} Generator;
typedef union {
    unsigned long long bits;
    struct {
        unsigned long long reserved : 30;
        unsigned long long height : 4;

    } dimensions;
    struct {
        unsigned char reserved[3];
        unsigned char low : 2;
        unsigned char width : 4;
    } packed;
} TransferSize;
/* Noise generator. Assumes power-of-two image dimensions. Field names inferred. */
struct Noise {
    unsigned char mode;
    unsigned char flags;
    unsigned char padding02[3];
    unsigned char format;
    unsigned char weight;
    unsigned char parameter07;
    Block *buffer;
    char reserved0c[0x4];
    unsigned short count;
    unsigned char mask;
    unsigned char base;
    unsigned short hold;
    unsigned short interval;
    unsigned short interval_18;
    unsigned short clearInterval;
    unsigned char parameter1c;
    unsigned char fill;
    unsigned char parameter1e;
    unsigned char parameter1f;
    unsigned char padding20[16];
    TransferSize size;
};
union Block {
    __int128 aligned;
    unsigned char bytes[16];
    short weights[8];
};
typedef union {
    unsigned long long word;
    unsigned char byte[8];
} TextureInfo;
typedef struct {
    unsigned char fifth_layer_filter_mode, preprocessing;
    unsigned char pad0[3];
    unsigned char format, blend, parameter;
    Block *pixels;
    char pad1[12];
    unsigned short repeat, reset;
    unsigned char option, level, horizontal, vertical;
    char pad2[16];
    TextureInfo texture;
} Surface;

extern void SyncDCache(void *, void *);
extern void InvalidDCache(void *, void *);
extern Block *work_buffer_get(int);
extern void texture_image_blend_borders(Block *, int, int, unsigned int);
extern void texture_particle_select(unsigned int);
extern int texture_particle_get_draw_kind(void);
extern void texture_filter_blur_signed(Block *, Block *, int, int);
extern void texture_filter_blur_signed_gain(Block *, Block *, int, int);
extern void texture_filter_double_pixels(Block *, int);
extern void texture_filter_blur(Block *, Block *, int, int);
extern void texture_filter_blur_gain(Block *, Block *, int, int);
extern void texture_filter_blur_contrast(Block *, Block *, int, int, unsigned int, unsigned int);
extern void texture_filter_blur_upward(unsigned char *,int,int,int);
static void noise_filter_scatter_dots(Noise *n, unsigned char *dst, int width, int height);
extern unsigned noise_filter_random_seed;
extern const Block noise_filter_fade_step_bytes;
extern int noise_gaussian_is_initialized;
extern unsigned int noise_random_state;
extern int noise_filter_dot_hold_count;
extern int noise_filter_static_double_count;
extern int noise_filter_static_blend_count;
extern int noise_filter_static_gain_count;
extern int noise_filter_buffer_index;
extern int noise_filter_buffered_double_count;
extern const Block noise_filter_blend_background_initial;
extern int noise_filter_buffered_gain_count;
extern int noise_gaussian_seed;
extern volatile unsigned noise_gaussian_random_maximum;
extern volatile float noise_gaussian_offset;
extern float noise_gaussian_scale;
extern float sqrtf(float);

/* Preserve the high bit when converting an unsigned count to float. */
static inline float floatCount(unsigned count)
{
    float value;
    if ((int)count >= 0) {
        value = (float)(int)count;
    } else {
        unsigned half = count >> 1;
        half |= count & 1;
        value = (float)(int)half;
        value += value;
    }
    return value;
}
static inline float normalize(float denominator, float numerator)
{
    return numerator / denominator;
}
void noise_gaussian_init(unsigned a, unsigned b)
{
    extern unsigned noise_gaussian_generator;
    if (!noise_gaussian_is_initialized) {
        float root, aCount, bCount, product, numerator;
        noise_gaussian_generator = a;
        noise_gaussian_is_initialized = 1;
        noise_gaussian_seed = 5;
        root = sqrtf((float)(3u * a));
        noise_gaussian_offset = root;
        aCount = floatCount(a);
        bCount = floatCount(b);
        noise_gaussian_random_maximum = b;
        noise_gaussian_scale = normalize(product = aCount * bCount, numerator = 2.0f * noise_gaussian_offset);
    }
}

float noise_random_gaussian(void)
{
    extern Generator noise_gaussian_generator;
    unsigned multiplier = 1664525u, increment = 1013904223u;
    unsigned state = noise_gaussian_generator.seed;
    float sum = 0.0f;
    int i;
    for (i = 0; i < noise_gaussian_generator.sample_count; i++) {
        state = state * multiplier + increment;
        sum += (float)state;
    }
    noise_gaussian_generator.seed = state;
    return noise_gaussian_generator.scale * sum - noise_gaussian_generator.offset;
}

 unsigned int noise_random_next(void) { noise_random_state=noise_random_state*0x19660du+0x3c6ef35fu; return noise_random_state; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
/* Volatile device register widths are inferred from the observed accesses. */

void noise_dma_to_scratchpad(int arg0,int arg1,int arg2)
{
    unsigned uVar1;

    do {
        uVar1 = (*(volatile unsigned int *)0x1000d400);
    } while ((uVar1 & 0x100) != 0);
    (*(volatile unsigned int *)0x1000d420) = arg2;
    (*(volatile unsigned int *)0x1000d480) = arg1;
    (*(volatile unsigned int *)0x1000d410) = arg0;
    (*(volatile unsigned int *)0x1000d400) = 0x101;
}

void noise_filter_apply_rising_blur(unsigned char *src, unsigned char *dst, int width, int height, unsigned mask, unsigned base)
{
    int x, y;
    unsigned increment = 1013904223;
    unsigned seed = noise_filter_random_seed;
    volatile unsigned *dma;
    for (y = height - 2; y < height; y++) {
        for (x = 0; x < width; x++) {
            seed = seed * 1664525 + increment;
            *(src + y * width + x) = base | ((seed >> 24) & mask);
        }
    }
    noise_filter_random_seed = seed;
    texture_filter_blur_upward(src, width, height - 3, height - 4);
    {
        volatile unsigned * const p = (volatile unsigned *)0x1000d000;
        while (*p & 0x100) {}
        dma = p;
    }
    dma[8] = width * height / 16;
    dma[32] = 0;
    dma[4] = (unsigned)dst & 0x0fffffff;
    dma[0] = 0x101;
    while (dma[0] & 0x100) {}
}

static void noise_filter_scatter_dots(Noise *n, unsigned char *dst, int width, int height)
{
    int x, y;
    unsigned increment = 1013904223;
    unsigned seed = noise_filter_random_seed;
    int i;
    int count = n->count, mask = n->mask, base = n->base;
    for (i = 0; i < count; i++) {
        seed = seed * 1664525 + increment;
        x = (seed >> 24) & (width - 1);
        seed = seed * 1664525 + increment;
        y = (seed >> 24) & (height - 1);
        seed = seed * 1664525 + increment;
        *(dst + x + y * width) = base | ((seed >> 23) & mask);
    }
    if (n->hold) {
        if (noise_filter_dot_hold_count >= n->interval) {
            noise_filter_random_seed = seed;
            noise_filter_dot_hold_count = 0;
        } else ++noise_filter_dot_hold_count;
    } else noise_filter_random_seed = seed;
}

/* SH3_RODATA 0x003c6750 */
void noise_filter_update_static_layer(Noise *transfer)
{
    Block *output;
    Block *current, *dest;
    int width, height, format;
    Block *scratch = (Block *)0x70000000;
    if (transfer->mode == 0) {
        return;
    }

    texture_particle_select(transfer->format);
    format = texture_particle_get_draw_kind();
    width = 1 << transfer->size.packed.width;
    height = 1 << transfer->size.dimensions.height;
    SyncDCache(transfer->buffer, transfer->buffer + 0x400);
    InvalidDCache(transfer->buffer, transfer->buffer + 0x400);
    noise_dma_to_scratchpad((int)transfer->buffer, 0, 0x400);
    while (*(volatile unsigned *)0x1000d400 & 0x100) {
    }
    if (transfer->flags & 2) {
        if (noise_filter_static_double_count >= transfer->clearInterval) {
            texture_filter_double_pixels(scratch, width * height);
            noise_filter_static_double_count = 0;
        } else {
            ++noise_filter_static_double_count;
        }
    }
    noise_filter_scatter_dots(transfer, (unsigned char *)scratch, width, height);
    output = (Block *)((unsigned)transfer->buffer | 0x20000000);

    if (format == 2 || format == 4) {
        texture_particle_draw_group(scratch, transfer->format);
        if (transfer->mode == 5) {
            texture_image_blend_borders(scratch, width, height, transfer->format);
        }
    }

    switch (transfer->mode) {
    case 1:
        texture_filter_blur_signed(scratch, output, width, height);
        break;
    case 2:
        texture_filter_blur(scratch, output, width, height);
        break;
    case 3:
        texture_filter_blur_gain(scratch, output, width, height);
        break;
    case 4:
        noise_filter_apply_rising_blur((unsigned char *)scratch, (unsigned char *)output, width, height, transfer->parameter1e, transfer->parameter1f);
        break;
    case 5:
        {
            Block weights, fill;
            int lane, block;
            const short *factors;
            const Block *background;
            current = scratch;
            dest = output;
            if (noise_filter_static_blend_count <= transfer->interval_18 || transfer->interval_18 < 2) {
                if (format == 3 || format == 5) {
                    texture_image_blend_borders(current, width, height, transfer->format);
                }
                for (lane = 0; lane < 8; ++lane) {
                    weights.weights[lane] = transfer->weight;
                    fill.bytes[lane] = fill.bytes[lane + 8] = transfer->fill;
                }
                for (block = 0, background = &fill, factors = weights.weights; block < (width * height >> 4); ) {
                    sh3_blend_bytes(dest, current, background, factors);
                    ++block;
                    ++current;
                    ++dest;
                }
                ++noise_filter_static_blend_count;
            } else {
                texture_filter_blur(current, output, width, height);
                noise_filter_static_blend_count = 0;
            }
        }
        break;
    case 6:
        texture_filter_blur_contrast(scratch, output, width, height, transfer->parameter1c, transfer->parameter07);
        break;
    case 7:
        if (noise_filter_static_gain_count >= transfer->interval_18) {
            texture_filter_blur_signed_gain(scratch, output, width, height);
            noise_filter_static_gain_count = 0;
        } else {
            texture_filter_blur_signed(scratch, output, width, height);
            ++noise_filter_static_gain_count;
        }
        break;
    }
    if (format == 3 || format == 5) {
        texture_particle_draw_group(output, transfer->format);
    }
    if (transfer->flags & 1) {
        Block weights;
        int blockCount;
        int lane;
        dest = (Block *)((unsigned)output & 0x0fffffffu);
        current = scratch;
        blockCount = (unsigned)(width * height) >> 4;
        for (lane = 0; lane < 8; ++lane) {
            weights.weights[lane] = transfer->weight;
        }
        for (; blockCount > 0; --blockCount) {
            sh3_blend_bytes(dest, dest, current, weights.weights);
            ++current;
            ++dest;
        }
    }
}

/* SH3_RODATA 0x003c6770 */
void noise_filter_update_buffered_layer(Surface *surface)
{
    Block *current, *out;
    int width, height, format;
    if (!surface->fifth_layer_filter_mode)
        return;

    noise_filter_buffer_index ^= 1;
    texture_particle_select(surface->format);
    format = texture_particle_get_draw_kind();
    width = 1 << (((unsigned long long)surface->texture.byte[3] << 58) >> 60);
    height = 1 << ((surface->texture.word << 30) >> 60);
    if (surface->fifth_layer_filter_mode != 5) {
        current = work_buffer_get(0);
        if (noise_filter_buffer_index) {
            out = (Block *)((char *)current + width * height);
            surface->pixels = out;
        } else {
            surface->pixels = current;
            out = current;
            current = (Block *)((char *)current + width * height);
        }
    } else {
        out = surface->pixels;
        current = out;
    }

    switch (surface->preprocessing) {
    case 2:
        if (noise_filter_buffered_double_count >= surface->reset) {
            texture_filter_double_pixels(current, width * height);
            noise_filter_buffered_double_count = 0;
        } else {
            ++noise_filter_buffered_double_count;
        }
        break;
    case 1: {
        Block offset = noise_filter_fade_step_bytes;
        Block *pixel = current;
        int i;
        /* The helper takes a const void *; passing exactly that type only
           decides which address register holds the offset. */
        const void *amount;

        for (amount = &offset, i = 0; i < (width * height) >> 4; ++i, ++pixel)
            sh3_subtract_bytes(pixel, pixel, amount);
        break;
    }
    }

    noise_filter_scatter_dots((Noise *)surface, (unsigned char *)current, width, height);
    if (format == 2 || format == 4) {
        texture_particle_draw_group(current, surface->format);
        if (surface->fifth_layer_filter_mode == 5)
            texture_image_blend_borders(current, width, height, surface->format);
    }

    switch (surface->fifth_layer_filter_mode) {
    case 1:
        texture_filter_blur_signed(current, out, width, height);
        break;
    case 2:
        texture_filter_blur(current, out, width, height);
        break;
    case 4:
        noise_filter_apply_rising_blur((unsigned char *)current, (unsigned char *)out, width, height, surface->horizontal, surface->vertical);
        break;
    case 5: {
        Block weights;
        Block previous = noise_filter_blend_background_initial;
        int lane;
        int i;
        Block *dst = out;
        const Block *background;
        const short *factors;

        if (format == 3 || format == 5)
            texture_image_blend_borders(current, width, height, surface->format);
        for (lane = 0; lane < 8; ++lane) {
            weights.weights[lane] = surface->blend;
            previous.bytes[lane] = previous.bytes[lane + 8] = surface->level;
        }
        for (i = 0, background = &previous, factors = weights.weights;
             i < (width * height) >> 4; ++i, ++current, ++dst)
            sh3_blend_bytes(dst, current, background, factors);
        break;
    }
    case 6:
        texture_filter_blur_contrast(current, out, width, height, surface->option, surface->parameter);
        break;
    case 7:
        if (noise_filter_buffered_gain_count >= surface->repeat) {
            texture_filter_blur_signed_gain(current, out, width, height);
            noise_filter_buffered_gain_count = 0;
        } else {
            texture_filter_blur_signed(current, out, width, height);
            ++noise_filter_buffered_gain_count;
        }
        break;
    }

    if (format == 3 || format == 5)
        texture_particle_draw_group(out, surface->format);
}
