#pragma once
#include <string>

struct Measurement {
    int year, month, day, hour, minute;
    double autoCons, exportW, importW, consumption, production;

    int getQuarter() const {
        if (hour < 6) return 0;
        if (hour < 12) return 1;
        if (hour < 18) return 2;
        return 3;
    }

    long long toMinutes() const {
        return (long long)year * 525600 + (long long)month * 43800 + (long long)day * 1440 + hour * 60 + minute;
    }
};