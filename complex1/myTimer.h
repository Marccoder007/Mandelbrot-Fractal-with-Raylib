#ifndef MYTIMER_H
#define MYTIMER_H

#include <ctime>

using namespace std;

struct my_timer {
    timespec start_time, end_time, diff;
    double av_nsec;
    int summed;

    my_timer() {
        av_nsec = 0;
        summed = 0;
    }

    /// This ONLY logs the current time to start_time.
    void start() {
        timespec_get(&start_time, TIME_UTC);
    }
    /// This ONLY logs the current time to end_time.
    void stop() {
        timespec_get(&end_time, TIME_UTC);
    }

    /// This computes diff and returns diff.tv_nsec.
    /// Calling it is required after every measurement to calculate and save a new diff.
    /// After that one call the diff is stored and accessible usnig nsec() and sec().
    time_t calc_nsec() {
        diff.tv_sec = end_time.tv_sec - start_time.tv_sec;
        diff.tv_nsec = end_time.tv_nsec - start_time.tv_nsec;
        if (diff.tv_nsec < 0) {
            diff.tv_nsec += (time_t)1e9;
            --diff.tv_sec;
        }
        return diff.tv_nsec;
    }

    /// This ONLY returns diff.tv_nsec.
    time_t nsec() {
        return diff.tv_nsec;
    }
    /// This ONLY returns diff.tv_sec.
    time_t sec() {
        return diff.tv_sec;
    }

    /// This calculates a new average difference based on current values of av_nsec, summed and diff contents (calculated previously using calc_nsec().
    /// Returns: newly calculated av_nsec.
    double add_to_avr() {
        double temp0 = 1. / (summed + 1);
        av_nsec *= temp0 * summed;
        av_nsec += (diff.tv_sec * (time_t)1e9 + diff.tv_nsec) * temp0;
        ++summed;
        return av_nsec;
    }

    /// Calls calc_nsec(), dumps the result, then returns add_to_avr()'s result.
    double calc_to_avr() {
        calc_nsec();
        return add_to_avr();
    }
};

#endif // MYTIMER_H
