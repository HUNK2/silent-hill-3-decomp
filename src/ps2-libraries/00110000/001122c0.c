typedef struct {
    char private_fields[0xa8];
    unsigned long long random_state;
} Reent;
extern Reent *D_0034c978;

int rand(void)
{
    Reent *arena = D_0034c978;
    unsigned long long next;
    next = arena->random_state * 6364136223846793005ULL + 1;
    arena->random_state = next;
    return (next >> 32) & 0x7fffffff;
}
