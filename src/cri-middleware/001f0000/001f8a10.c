/* Archive header reader. Table widths and allocation beyond the first
   file size are inferred from the caller's storage layout. */
typedef unsigned char Byte;
typedef struct { char mode,status; } Reader;
typedef struct {
    int field0,size,count;
    unsigned short entries;
    char other[266];
    short start,blocks[1];
} Archive;
extern Archive *D_0036ca20[];
extern Reader *D_0036cf50;
extern int D_0036cf54,D_0036cf4c,D_0036cf5c;
extern Byte *D_0036cf58;
extern char D_003bffd0[],D_003c0008[],D_003c0010[],D_003c0048[];
extern void cri_error_report(const char *), adxf_end_partition_load(void);
extern int ADXF_GetStat(Reader *), ADXF_ReadNw(Reader *,int,Byte *);
extern int memcmp(const void *,const void *,int);
int FUN_001f8a28(int);

int ADXF_GetPtStat(int index)
{
    return FUN_001f8a28(index);
}

int FUN_001f8a28(int index)
{
    int status;
    int i;
    int limit;
    Archive *archive;
    short *start;
    short *blocks;

    if (index != D_0036cf54) {
        cri_error_report(D_003bffd0);
        return -3;
    }
    status = ADXF_GetStat(D_0036cf50);
    if (status != 3) {
        return status;
    }
    archive = D_0036ca20[index];
    start = &archive->start;
    blocks = archive->blocks;
    if (!archive->count) {
        const Byte *header;
        const Byte *countLow;
        const Byte *countHigh;

        if (memcmp(D_0036cf58, D_003c0008, 3)) {
            cri_error_report(D_003c0010);
            adxf_end_partition_load();
            return 4;
        }
        header = D_0036cf58;
        countLow = header + 4;
        countHigh = header + 5;
        if ((*countLow | (*countHigh << 8) | (header[6] << 16) | (header[7] << 24)) > 0x10000) {
            cri_error_report(D_003c0048);
            adxf_end_partition_load();
            return 4;
        }
        archive->count = archive->entries = *countLow | (*countHigh << 8);
        archive->size = ((archive->count * 2 + 284u) >> 2) << 2;
        *start = (header[8] | (header[9] << 8) | (header[10] << 16) | (header[11] << 24)) / 2048;
        i = 3;
    } else {
        i = 1;
    }
    limit = D_0036cf5c * 512;
    for (; i < limit; i += 2) {
        blocks[D_0036cf4c++] = ((((const Byte *)&((const int *)D_0036cf58)[i])[0] | (((const Byte *)&((const int *)D_0036cf58)[i])[1] << 8) | (((const Byte *)&((const int *)D_0036cf58)[i])[2] << 16) | (((const Byte *)&((const int *)D_0036cf58)[i])[3] << 24)) + 2047) / 2048;
        if (D_0036cf4c >= archive->count) {
            adxf_end_partition_load();
            status = 3;
            break;
        }
    }
    if (i >= limit) {
        if (ADXF_ReadNw(D_0036cf50, D_0036cf5c, D_0036cf58) < 0) {
            adxf_end_partition_load();
            status = 4;
        } else {
            status = D_0036cf50->status;
        }
    }
    return status;
}
