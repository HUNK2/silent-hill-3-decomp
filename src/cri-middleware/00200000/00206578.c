/* File-list records have eight bytes before the separate name storage. */
typedef struct {
    void *entries;
    int count, nameOffset, nameStrideMinusOne;
} ImageTable;

extern ImageTable D_0037a330;
extern void *memcpy(void *, const void *, unsigned int);
extern void dvci_convert_path(char *);

int dvci_parse_file_list(void *output, char *input, int maximum, int width)
{
    int i;
    int start = 0;
    int count = 0;

    for (i = 0; input[i] != 0; i++) {
        char *name;
        int length;

        if (input[i] == '\n' || input[i] == 0) {
            length = i - start;
            if (input[i - 1] == '\r')
                input[i - 1] = 0;
            name = (char *)output + maximum * 8 + count * (width + 1);
            memcpy(name, input + start, length);
            dvci_convert_path(name);
            start = i + 1;
            count++;
            if (count == maximum)
                break;
        }
    }
    if (D_0037a330.entries == 0) {
        D_0037a330.nameStrideMinusOne = width;
        D_0037a330.entries = output;
        D_0037a330.nameOffset = maximum;
        D_0037a330.count = count;
    }
    return count;
}
