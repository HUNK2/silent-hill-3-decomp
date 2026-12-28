/* movie/movie_picture_packets: 0x002b44f0 to 0x002b5500. The grouping is likely. */

#include "vector.h"
#include "game/movie/movie_picture_packets.h"

/* Build one 16-byte GIF tag and advance the packet cursor. */
typedef struct {
    unsigned loopsAndEnd;
    unsigned mode;
    unsigned registerLow;
    int registerHigh;
} GifTag;
/* Inferred VIF packet stream over column-major 16x16 blocks. Two
   64-byte planes follow 256 bytes of samples per block. Assumes
   aligned DMA addresses, valid dimensions and sufficient output space.
   Helper signatures and meanings of coordinate deltas provisional. */

typedef struct { Quad data[2]; } Packet;
typedef struct { unsigned char data[256], cb[64], cr[64]; } Block;

extern void sceVif1PkInit(Packet *,void *);
extern void sceVif1PkReset(Packet *);
extern void sceVif1PkTerminate(Packet *);
extern int sceVif1PkCnt(void *, int);
extern void sceVif1PkRef(Packet *,unsigned long,int,int,unsigned,int);
extern void sceVif1PkCall(Packet *,void *,int);
extern void sceVif1PkEnd(Packet *,int);
extern void sceVif1PkOpenDirectCode(Packet *,int);
extern void sceVif1PkCloseDirectCode(Packet *);
extern void sceVif1PkOpenGifTag(Packet *,Quad);
extern void sceVif1PkCloseGifTag(Packet *);
extern void sceVif1PkAddCode(Packet *,unsigned);
extern int sceVif1PkAddData(void *, int);
extern void sceVif1PkAddUpkData32(Packet *,int);
extern void sceVif1PkAddUpkData128(Packet *,Quad);
extern void sceVif1PkAddGsAD(Packet *,int,int);
extern GifTag *movie_picture_make_gif_tag(GifTag *out, long long registers, unsigned count, unsigned format, unsigned primitive, unsigned preset, unsigned endOfPacket, unsigned loops);
extern unsigned movie_picture_setup_chain_origin[];
extern unsigned char movie_picture_two_weight_program_first[];
extern unsigned char movie_picture_two_weight_program_second[];
extern unsigned char movie_picture_one_weight_program_first[];
extern unsigned char movie_picture_one_weight_program_second[];
extern int movie_picture_vu_buffer_addresses[];

void movie_picture_init_chain_table(unsigned char * object0)
{
    *(unsigned char * *)(object0) = movie_picture_two_weight_program_first;
    *(unsigned char * *)(object0 + 4) = movie_picture_two_weight_program_second;
    *(unsigned char * *)(object0 + 16) = movie_picture_one_weight_program_first;
    *(unsigned char * *)(object0 + 20) = movie_picture_one_weight_program_second;
}

void movie_picture_patch_chain(unsigned (*table)[2], int row, int column, unsigned first, unsigned second)
{
    extern unsigned movie_picture_setup_chain[];
    unsigned v = table[row][column];
    unsigned *a = (unsigned *)(((unsigned)movie_picture_setup_chain & 0x0fffffff) | 0x20000000);
    unsigned *b;
    a[1] = v;
    b = (unsigned *)(((unsigned)movie_picture_setup_chain_origin & 0x0fffffff) | 0x20000000);
    b[0] = first;
    b[1] = second;
}

GifTag *movie_picture_make_gif_tag(GifTag *out, long long registers, unsigned count,
                    unsigned format, unsigned primitive, unsigned preset,
                    unsigned endOfPacket, unsigned loops)
{
    out->loopsAndEnd = (endOfPacket << 15) | loops;
    out->mode = (count << 28) | ((format << 26) |
                ((preset << 14) | (primitive << 15)));
    out->registerLow = (unsigned)(registers & 0xffffffffu);
    out->registerHigh = (int)((unsigned long long)registers >> 32);
    return out + 1;
}

void movie_picture_build_two_line_edges(void *out,void *input,int width,int height)
{
    extern char movie_picture_setup_chain[];
    Packet p;
    Quad tag, end;
    int slot=1,next;
    int col,row,cols=width>>4,rows=height>>4;
    int prevX,prevY,x,y;
    Block *base=input;
    sceVif1PkInit(&p,out);
    sceVif1PkReset(&p);
    sceVif1PkCall(&p,movie_picture_setup_chain,0);
    sceVif1PkCnt(&p,0);
    sceVif1PkAddCode(&p,0x10000000);
    sceVif1PkAddCode(&p,0x01000404);
    (__int128 *)movie_picture_make_gif_tag((GifTag *)&tag,0x51,2,0,0,1,1,128);
    sceVif1PkAddCode(&p,0x6c010007);
    sceVif1PkAddUpkData128(&p,tag);
    sceVif1PkAddCode(&p,0x6c01015a);
    sceVif1PkAddUpkData128(&p,tag);
    sceVif1PkAddCode(&p,0x6c0102ad);
    sceVif1PkAddUpkData128(&p,tag);
    prevY=prevX=0;
    for(col=0;col<cols;col++){
        for(row=0;row<rows;row++){
            Block *cur=base+(row+col*rows);
            int *address;
            int adj,offset,other;
            unsigned char *src;
            next=(slot+1)%3;
            x=col*256;
            y=row*128;
            sceVif1PkCnt(&p,0);
            address=&movie_picture_vu_buffer_addresses[slot];
            sceVif1PkAddCode(&p,(*address+1)|0x64020000);
            sceVif1PkAddUpkData32(&p,movie_picture_vu_buffer_addresses[next]);
            sceVif1PkAddUpkData32(&p,0);
            sceVif1PkAddUpkData32(&p,x-prevX);
            sceVif1PkAddUpkData32(&p,y-prevY);
            sceVif1PkAddCode(&p,0x20000000);
            sceVif1PkAddData(&p,0xbcbcbcbc);
            sceVif1PkRef(&p,(unsigned long)cur&0xfffffff,16,0,(*address+3)|0x72004000,0);
            if(col<cols-1){
                offset=0;
                adj=col+1;
            }else{
                offset=-7;
                adj=col;
            }
            if(row>0) src=base[row+adj*rows-1].cb+48;
            else src=base[row+adj*rows].cb;
            movie_picture_set_write_mask((void *)(&p), 0x20000000, 0xf3f3f3f3);
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, offset+(*address+19), 16, 16);
            if(row<rows-1) src=base[row+adj*rows+1].cb;
            else src=base[row+adj*rows].cb+48;
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, offset+(*address+99), 16, 16);
            other=row+adj*rows;
            movie_packet_add_image_ref((void *)(&p), (void *)(base[other].cb), 0x72, offset+(*address+35), 64, 16);
            if(row>0) src=base[row+col*rows-1].cb+48;
            else src=cur->cb;
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, *address+179, 16, 16);
            if(row<rows-1) src=base[row+col*rows+1].cb;
            else src=cur->cb+48;
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, *address+259, 16, 16);
            movie_packet_add_image_ref((void *)(&p), (void *)(cur->cb), 0x72, *address+195, 64, 16);
            if(row>0) src=base[other-1].cr+48;
            else src=base[other].cr;
            movie_picture_set_write_mask((void *)(&p), 0x20000000, 0xcfcfcfcf);
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, offset+(*address+19), 16, 16);
            if(row<rows-1) src=base[other+1].cr;
            else src=base[other].cr+48;
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, offset+(*address+99), 16, 16);
            movie_packet_add_image_ref((void *)(&p), (void *)(base[other].cr), 0x72, offset+(*address+35), 64, 16);
            if(row>0) src=base[row+col*rows-1].cr+48;
            else src=cur->cr;
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, *address+179, 16, 16);
            if(row<rows-1) src=base[row+col*rows+1].cr;
            else src=cur->cr+48;
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, *address+259, 16, 16);
            movie_packet_add_image_ref((void *)(&p), (void *)(cur->cr), 0x72, *address+195, 64, 16);
            sceVif1PkCnt(&p,0);
            sceVif1PkAddCode(&p,0x11000000);
            sceVif1PkAddCode(&p,0x17000000);
            prevX=x;
            prevY=y;
            slot=next;
        }
    }
    sceVif1PkCnt(&p,0);
    sceVif1PkAddCode(&p,0x150007fc);
    sceVif1PkEnd(&p,0);
    sceVif1PkAddCode(&p,0x11000000);
    sceVif1PkOpenDirectCode(&p,0);
    (__int128 *)movie_picture_make_gif_tag((GifTag *)&end,14,1,0,0,0,1,0);
    sceVif1PkOpenGifTag(&p,end);
    sceVif1PkAddGsAD(&p,0x61,0);
    sceVif1PkCloseGifTag(&p);
    sceVif1PkCloseDirectCode(&p);
    sceVif1PkAddCode(&p,0x11000000);
    sceVif1PkTerminate(&p);
}

void movie_picture_build_one_line_edges(void *out,void *input,int width,int height)
{
    extern char movie_picture_setup_chain[];
    Packet p;
    Quad tag, end;
    int slot=1,next;
    int col,row,cols=width>>4,rows=height>>4;
    int prevX,prevY,x,y;
    Block *base=input;
    sceVif1PkInit(&p,out);
    sceVif1PkReset(&p);
    sceVif1PkCall(&p,movie_picture_setup_chain,0);
    sceVif1PkCnt(&p,0);
    sceVif1PkAddCode(&p,0x10000000);
    sceVif1PkAddCode(&p,0x01000404);
    (__int128 *)movie_picture_make_gif_tag((GifTag *)&tag,0x51,2,0,0,1,1,128);
    sceVif1PkAddCode(&p,0x6c010007);
    sceVif1PkAddUpkData128(&p,tag);
    sceVif1PkAddCode(&p,0x6c01015a);
    sceVif1PkAddUpkData128(&p,tag);
    sceVif1PkAddCode(&p,0x6c0102ad);
    sceVif1PkAddUpkData128(&p,tag);
    prevY=prevX=0;
    for(col=0;col<cols;col++){
        for(row=0;row<rows;row++){
            Block *cur=base+(row+col*rows);
            int *address;
            int adj,offset,other;
            unsigned char *src;
            int bias;
            next=(slot+1)%3;
            x=col*256;
            y=row*128;
            sceVif1PkCnt(&p,0);
            address=&movie_picture_vu_buffer_addresses[slot];
            sceVif1PkAddCode(&p,(*address+1)|0x64020000);
            sceVif1PkAddUpkData32(&p,movie_picture_vu_buffer_addresses[next]);
            sceVif1PkAddUpkData32(&p,0);
            sceVif1PkAddUpkData32(&p,x-prevX);
            sceVif1PkAddUpkData32(&p,y-prevY);
            sceVif1PkAddCode(&p,0x20000000);
            sceVif1PkAddData(&p,0xbcbcbcbc);
            sceVif1PkRef(&p,(unsigned long)cur&0xfffffff,16,0,(*address+3)|0x72004000,0);
            if(col<cols-1){
                offset=0;
                adj=col+1;
            }else{
                offset=-7;
                adj=col;
            }
            if(row>0){
                src=base[row+adj*rows-1].cb+48;
                bias=0;
            }else{
                src=base[row+adj*rows].cb;
                bias=8;
            }
            movie_picture_set_write_mask((void *)((int)&p), 0x20000000, 0xf3f3f3f3);
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(offset+(*address+19)), 16, 16);
            if(row<rows-1){
                src=base[row+adj*rows+1].cb;
                bias=0;
            }else{
                src=base[row+adj*rows].cb+48;
                bias=-8;
            }
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(offset+(*address+99)), 16, 16);
            other=row+adj*rows;
            movie_packet_add_image_ref((void *)(&p), (void *)(base[other].cb), 0x72, offset+(*address+35), 64, 16);
            if(row>0){
                src=base[row+col*rows-1].cb+48;
                bias=0;
            }else{
                src=cur->cb;
                bias=8;
            }
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(*address+179), 16, 16);
            if(row<rows-1){
                src=base[row+col*rows+1].cb;
                bias=0;
            }else{
                src=cur->cb+48;
                bias=-8;
            }
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(*address+259), 16, 16);
            movie_packet_add_image_ref((void *)(&p), (void *)(cur->cb), 0x72, *address+195, 64, 16);
            if(row>0){
                src=base[other-1].cr+48;
                bias=0;
            }else{
                src=base[other].cr;
                bias=8;
            }
            movie_picture_set_write_mask((void *)((int)&p), 0x20000000, 0xcfcfcfcf);
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(offset+(*address+19)), 16, 16);
            if(row<rows-1){
                src=base[other+1].cr;
                bias=0;
            }else{
                src=base[other].cr+48;
                bias=-8;
            }
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(offset+(*address+99)), 16, 16);
            movie_packet_add_image_ref((void *)(&p), (void *)(base[other].cr), 0x72, offset+(*address+35), 64, 16);
            if(row>0){
                src=base[row+col*rows-1].cr+48;
                bias=0;
            }else{
                src=cur->cr;
                bias=8;
            }
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(*address+179), 16, 16);
            if(row<rows-1){
                src=base[row+col*rows+1].cr;
                bias=0;
            }else{
                src=cur->cr+48;
                bias=-8;
            }
            movie_packet_add_image_ref((void *)(&p), (void *)src, 0x72, bias+(*address+259), 16, 16);
            movie_packet_add_image_ref((void *)(&p), (void *)(cur->cr), 0x72, *address+195, 64, 16);
            sceVif1PkCnt(&p,0);
            sceVif1PkAddCode(&p,0x11000000);
            sceVif1PkAddCode(&p,0x17000000);
            prevX=x;
            prevY=y;
            slot=next;
        }
    }
    sceVif1PkCnt(&p,0);
    sceVif1PkAddCode(&p,0x150007fc);
    sceVif1PkEnd(&p,0);
    sceVif1PkAddCode(&p,0x11000000);
    sceVif1PkOpenDirectCode(&p,0);
    (__int128 *)movie_picture_make_gif_tag((GifTag *)&end,14,1,0,0,0,1,0);
    sceVif1PkOpenGifTag(&p,end);
    sceVif1PkAddGsAD(&p,0x61,0);
    sceVif1PkCloseGifTag(&p);
    sceVif1PkCloseDirectCode(&p);
    sceVif1PkAddCode(&p,0x11000000);
    sceVif1PkTerminate(&p);
}

void movie_picture_build_packet(char *arg0, int arg1, char *arg2, int arg3, int arg4)
{
    switch (arg1) {
    case 0:
        movie_picture_build_two_line_edges((void *)arg0, (void *)arg2, arg3, arg4);
        break;
    case 2:
        movie_picture_build_one_line_edges((void *)arg0, (void *)arg2, arg3, arg4);
        break;
    }
}

#pragma divbyzerocheck on
int movie_packet_add_image_ref(char *a, char *b, unsigned c, unsigned d, unsigned e, unsigned f) {
    extern int sceVif1PkRef(int,unsigned,unsigned,int,unsigned,int); return sceVif1PkRef((int)a,(int)b&0x0fffffff,e/f,0,(c<<24)|(e<<16)|0x4000|d,0); }
#pragma divbyzerocheck reset

void movie_picture_set_write_mask(char *arg0, int arg1, int arg2)
{
    sceVif1PkCnt((void *)arg0,0);
    sceVif1PkAddData((void *)arg0,arg1);
    sceVif1PkAddData((void *)arg0,arg2);
}
