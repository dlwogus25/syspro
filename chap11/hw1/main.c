#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void (*signal(int signo, void (*func)(int)))(int)
{
    struct sigaction act, oldact;

    act.sa_handler = func;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    if (sigaction(signo, &act, &oldact) < 0)
        return SIG_ERR;

    return oldact.sa_handler;
}

void handler(int signo)
{
    printf("Wake up\n");
    exit(0);
}

int main(void)
{
    int i;

    signal(SIGALRM, handler);

    alarm(5);

    for (i = 1; i <= 4; i++) {
        sleep(1);
        printf("%d second\n", i);
    }

    pause();

    return 0;
}
