#ifndef CYCLE_TIMER_H
#define CYCLE_TIMER_H
#include <chrono>
class CycleTimer {
public:
    static double currentSeconds() {
        auto now = std::chrono::steady_clock::now().time_since_epoch();
        return std::chrono::duration<double>(now).count();
    }
};
#endif
