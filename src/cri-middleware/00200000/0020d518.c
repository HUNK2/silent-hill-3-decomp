/* The archive view contains a sequence of tagged, length-prefixed records. */
typedef struct {
    const signed char *start;
    unsigned int size;
} ArchiveView;

extern int strncmp(const signed char *, const signed char *, unsigned int);
extern unsigned int sj_tag_parse_size(const signed char *);
extern void sj_tag_get_data(const signed char *, unsigned int *);

const signed char *sj_tag_search(const ArchiveView *archive, const signed char *tag,
                              const signed char *stopTag, unsigned int *details)
{
    const signed char *record, *end;
    int inRange;
    details[0] = 0;
    details[1] = 0;
    end = archive->start + archive->size;
    record = archive->start;
    while ((inRange = record < end)) {
        if (strncmp(record, tag, 7) == 0) {
            sj_tag_get_data(record, details);
            break;
        }
        if (stopTag != 0 && strncmp(record, stopTag, 7) == 0)
            return 0;
        record += sj_tag_parse_size(record + 8) + 16;
    }
    return inRange ? record : 0;
}
