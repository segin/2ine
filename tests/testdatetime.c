#define INCL_DOS
#include <os2.h>
#include <stdio.h>

int main(void)
{
    DATETIME dt;
    APIRET rc;

    rc = DosGetDateTime(&dt);
    if (rc != NO_ERROR) {
        fprintf(stderr, "DosGetDateTime failed: %u\n", (unsigned int) rc);
        return 1;
    }

    printf("Date: %04u-%02u-%02u\n", dt.year, dt.month, dt.day);
    printf("Time: %02u:%02u:%02u.%02u\n", dt.hours, dt.minutes, dt.seconds, dt.hundredths);
    printf("Timezone: %d\n", dt.timezone);
    printf("Weekday: %u\n", dt.weekday);

    // Basic sanity checks
    if (dt.month < 1 || dt.month > 12) return 2;
    if (dt.day < 1 || dt.day > 31) return 3;
    if (dt.hours > 23) return 4;
    if (dt.minutes > 59) return 5;
    if (dt.seconds > 60) return 6; // OS/2 logic handles 60->59 but still.
    if (dt.hundredths > 99) return 7;

    printf("DosGetDateTime sanity checks passed!\n");

    return 0;
}
