#include "signal_handling.hh"

#include <csignal>
#include <iostream>

#include "logger.hh"
#include "screen.hh"

static void handler(int signum)
{
    switch (signum)
    {
    case SIGINT:
    case SIGTERM:
        // TODO cleanup

        // Exit Alternate screen
        std::cout << "\033[?1049l";
        std::cout.flush();

        signal(signum, SIG_DFL);
        raise(signum);
        break;

    case SIGWINCH:
        info("Got a SIGWINCH");
        Screen::instance().set_size();
        break;

    case SIGTSTP:
        // Exit Alternate screen
        info("Got a SIGTSTP");

        std::cout << "\033[?1049l";
        std::cout.flush();
        signal(SIGTSTP, SIG_DFL);
        raise(SIGTSTP);
        break;

    case SIGCONT:
        info("Got a SIGCONT");

        // Enter Alternate screen
        std::cout << "\033[?1049h";
        signal(SIGTSTP, handler);
        break;

    case SIGPIPE:
        break;

    default:
        return;
    }
}

void init_handler()
{
    struct sigaction sa;
    sa.sa_flags = 0;
    sa.sa_handler = handler;

    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGWINCH, &sa, NULL);
    sigaction(SIGTSTP, &sa, NULL);
    sigaction(SIGCONT, &sa, NULL);
    sigaction(SIGPIPE, &sa, NULL);
}
