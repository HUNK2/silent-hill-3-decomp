/* Field types and callback signatures are inferred from register use. */
extern void adxf_start_partition_load(int, int, int, int, int, int, int, int);

void adxf_load_partition_by_name_buf(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    adxf_start_partition_load(arg0, 0, 0, arg1, arg2, arg3, arg4, arg5);
}
