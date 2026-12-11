#ifndef APP_DATE_TIME_TYPE_H
#define APP_DATE_TIME_TYPE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    short int year;
    char month;
    char day;
    char hour;
    char minutes;
    char seconds;
    char weekDay;
} DateTime;

#ifdef __cplusplus
}
#endif

#endif /* APP_DATE_TIME_TYPE_H */
