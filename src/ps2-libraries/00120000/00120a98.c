typedef struct {
    unsigned char reserved[5];
    unsigned char day;
    unsigned char month;
    unsigned char year;
} Date;
typedef struct { unsigned char days[12]; } MonthLengths;

extern const MonthLengths D_003bc218;

void scf_clock_previous_day(Date *date)
{
    MonthLengths lengths;
    --date->day;
    lengths = D_003bc218;
    if ((date->year & 3) == 0)
        lengths.days[1] = 29;
    if (date->day == 0) {
        if (--date->month == 0) {
            int year = date->year;
            date->year = year ? year - 1 : 99;
            date->month = 12;
        }
        date->day = lengths.days[date->month - 1];
    }
}


