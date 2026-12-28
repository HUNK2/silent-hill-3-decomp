/* Two halfwords select the hardware layout used to calculate tile usage. */
typedef struct { unsigned long long layout; } DisplayConfig;
extern const DisplayConfig *sceGsGetGParam(void);

short gs_get_frame_page_count(short mode, short width, short height)
{
    const DisplayConfig *config = sceGsGetGParam();
    int columns = (width + 63) / 64;
    int rows;
    short tiles;
    if (mode & 2)
        rows = (height + 63) / 64;
    else
        rows = (height + 31) / 32;
    if ((config->layout & 0x0000ffff0000ffffull) == 1)
        tiles = columns * rows;
    else
        tiles = columns * rows * 2;
    return tiles;
}


