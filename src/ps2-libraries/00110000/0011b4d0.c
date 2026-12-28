/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_003bbea0[];
extern unsigned char D_003bbec8[];
extern int mpeg_get_bits(unsigned char *, int);
extern void mpeg_ipu_wait_idle(unsigned char *);
extern void mpeg_ipu_send_command(unsigned char *, int);
extern void mpeg_report_error(unsigned char *, void *);

void mpeg_parse_quant_matrix_ext(unsigned char * object0)
{
    int result0;
    int result8;
    int result16;
    int result20;

    result0 = mpeg_get_bits(object0, 1);
    *(int *)(object0 + 0x840) = result0;
    if (result0 != 0) {
        mpeg_ipu_wait_idle(object0);
        mpeg_ipu_send_command(object0, 0x50000000);
        mpeg_ipu_wait_idle(object0);
    }
    result8 = mpeg_get_bits(object0, 1);
    *(int *)(object0 + 0x844) = result8;
    if (result8 != 0) {
        mpeg_ipu_wait_idle(object0);
        mpeg_ipu_send_command(object0, 0x58000000);
        mpeg_ipu_wait_idle(object0);
    }
    result16 = mpeg_get_bits(object0, 1);
    if (result16 != 0) {
        mpeg_report_error(object0, D_003bbea0);
    }
    result20 = mpeg_get_bits(object0, 1);
    if (result20 != 0) {
        mpeg_report_error(object0, D_003bbec8);
        return;
    }
}
