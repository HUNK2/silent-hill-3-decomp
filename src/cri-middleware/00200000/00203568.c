/* Field types and callback signatures are inferred from register use. */
extern int cvfs_find_device(int);

int cvfs_is_device_registered(int arg0)
{
    int result0;

    result0 = cvfs_find_device(arg0);
    return (result0 != 0);
}
