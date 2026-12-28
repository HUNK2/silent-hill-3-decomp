/* Field types and callback signatures are inferred from register use. */
extern int sj_tag_parse_size(int);

void sj_tag_get_data(int arg0, unsigned char * object1)
{
    int result0;

    *(int *)(object1) = (arg0 + 16);
    result0 = sj_tag_parse_size((arg0 + 8));
    *(int *)(object1 + 4) = result0;
}
