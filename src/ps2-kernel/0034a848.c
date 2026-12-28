/* The second and third arguments are forwarded to the copied kernel routine. */
extern int KERNEL_0034a568(unsigned int, void *, void *);

int kernel_set_alarm(unsigned int index, void *handler, void *context)
{
    int result = KERNEL_0034a568((unsigned short)index, handler, context);
    sh3_ee_sync_loads();
    return result;
}
