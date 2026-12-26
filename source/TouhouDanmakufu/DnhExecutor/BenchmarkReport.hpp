#pragma once
#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>
#include <cstdio>

namespace benchmark {
struct Row {
    int frame, shots, enemies, items;
    long long score;
    int x, y;
    unsigned state;
    double work, render, present, wait, active, interval, scripts, objects, collision, clear;
};

struct Stats {
    double mean, median, p95, p99, maximum, low;
    int over;
    explicit Stats(std::vector<double> v) {
        std::sort(v.begin(), v.end());
        size_t n = v.size();
        mean = std::accumulate(v.begin(), v.end(), 0.0) / n;
        median = (v[n/2] + v[(n-1)/2]) / 2;
        p95 = v[(95*n+99)/100-1];
        p99 = v[(99*n+99)/100-1];
        maximum = v.back();
        over = int(v.end() - std::upper_bound(v.begin(), v.end(), 1000.0/60));
        size_t count = (n+99)/100;
        double slow = std::accumulate(v.end()-count, v.end(), 0.0);
        low = slow > 0 ? count * 1000.0 / slow : 0;
    }
    void Write(FILE* out, int n) const {
        fprintf(out, ",%.6f,%.6f,%.6f,%.6f,%.6f,%d,%.6f", mean, median, p95, p99, maximum, over, over*100.0/n);
    }
};

inline void Summarize(FILE* out, const char* name, const std::vector<Row>& rows, int warmup, int length,
                      double init, double cpuMs, unsigned long long memory) {
    std::vector<double> active, interval;
    double clear = 0;
    for(const auto& r : rows) {
        clear = (std::max)(clear, r.clear);
        if(r.frame <= warmup || r.frame > warmup + length)continue;
        active.push_back(r.active);
        interval.push_back(r.interval);
    }
    if(active.empty())return;
    Stats a(active), b(interval);
    const int n = int(active.size());
    fprintf(out,"%s,%d,%d,0,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%llu",
        name, n, n, n*b.mean/1000, n/60.0, 1000/b.mean, 1000/b.mean, b.low, init, clear, cpuMs, memory);
    a.Write(out,n);
    b.Write(out,n);
    fputc('\n',out);
}
}
