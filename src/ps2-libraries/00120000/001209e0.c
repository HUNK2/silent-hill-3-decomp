typedef struct {
    unsigned char reserved[5];
    unsigned char day;
    unsigned char month;
    unsigned char year;
} Date;
typedef struct { signed char days[12]; } MonthLengths;

extern const MonthLengths D_003bc218;

void scf_clock_next_day(Date *date)
{
    MonthLengths lengths;
    ++date->day;
    lengths = D_003bc218;
    if ((date->year & 3) == 0)
        lengths.days[1] = 29;
    if (date->day > lengths.days[date->month - 1]) {
        date->day = 1;
        if (++date->month == 13) {
            int year = date->year;
            if (year == 99)
                date->year = 0;
            else
                date->year = year + 1;
            date->month = 1;
        }
    }
}

