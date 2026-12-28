/* Field types and callback signatures are inferred from register use. */
extern int adxm_vsync_handler(int);

int adxm_exec_vsync(int arg0)
{
    return adxm_vsync_handler(arg0);
}
