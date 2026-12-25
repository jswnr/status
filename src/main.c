#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main(void)
{
    char buf[32];

    for (;;) {
        time_t now = time(NULL);
        struct tm *tm = localtime(&now);

        if (tm && strftime(buf, sizeof buf, "%H:%M", tm)) {
            puts(buf);
            fflush(stdout);
        }
        sleep(60 - now % 60);
    }
}
