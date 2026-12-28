/* Field types and callback signatures are inferred from register use. */
extern void memset(int, int, int);
extern void strncpy(int, int, int);
extern void sj_tag_format_size(int, int);

void sj_tag_init(unsigned char * object0, int arg1)
{
    int value0;
    int value1;
    int value4;
    int value7;
    int value8;

    value0 = *(int *)(object0);
    value1 = *(int *)(object0 + 4);
    memset(value0, 0, value1);
    value4 = *(int *)(object0);
    strncpy(value4, arg1, 7);
    value7 = *(int *)(object0 + 4);
    value8 = *(int *)(object0);
    sj_tag_format_size((value7 + -16), (value8 + 8));
}
