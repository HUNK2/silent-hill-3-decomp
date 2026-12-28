/* Field types and callback signatures are inferred from register use. */
extern void cvfs_finish(void);

void adxstm_finish(void)
{
    cvfs_finish();
}
