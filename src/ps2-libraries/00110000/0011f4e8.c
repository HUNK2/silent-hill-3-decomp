/* Per-channel fields cleared after the underlying operation succeeds. */
typedef struct {
    int first, second, third;
    unsigned char opaque[0x324];
} Channel;
extern Channel D_003cff40[];
extern int sceDbcDeleteSocket(int);

int scePad2DeleteSocket(int index)
{
    int result = sceDbcDeleteSocket(index);
    if (result < 0)
        return result;
    D_003cff40[index].first = 0;
    D_003cff40[index].second = 0;
    D_003cff40[index].third = 0;
    return 1;
}


