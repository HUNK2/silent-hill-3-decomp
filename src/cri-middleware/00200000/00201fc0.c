/* Field types and callback signatures are inferred from register use. */

void cvfs_free_handle(unsigned char * object0)
{
    *(int *)(object0) = 0;
    *(int *)(object0 + 4) = 0;
}
