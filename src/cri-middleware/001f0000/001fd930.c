/* Field types and callback signatures are inferred from register use. */
extern int cvFsGetFileSize(int);

int adxstm_get_fname_size(int arg0, unsigned char * object1)
{
    int result0;

    result0 = cvFsGetFileSize(arg0);
    *(int *)(object1) = result0;
    return 1;
}
