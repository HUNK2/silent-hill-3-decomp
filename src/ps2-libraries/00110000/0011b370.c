extern int mpeg_get_bits(void *,int);
extern void mpeg_skip_bits(void *,int);

void candidate(void *p)
{
    while(mpeg_get_bits(p,1)) mpeg_skip_bits(p,8);
}
