#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Config {
    std::string modele;
    double d_min;
    double d_max;
    double c;
};

double Clamp01(double v) {
    return std::max(0.0, std::min(1.0, v));
}

double CalculerGain(const Config& cfg, double dist) {
    if (cfg.modele == "INVERSE") {
        if (dist < cfg.d_min) {
            return 1.0;
        }
        if (dist > cfg.d_max) {
            return 0.0;
        }
        return cfg.d_min / (cfg.d_min + cfg.c * (dist - cfg.d_min));
    }
    if (cfg.modele == "LINEAIRE") {
        const double raw = 1.0 - cfg.c * (dist - cfg.d_min) / (cfg.d_max - cfg.d_min);
        return Clamp01(raw);
    }
    if (cfg.modele == "EXPONENTIEL") {
        if (dist < cfg.d_min) {
            return 1.0;
        }
        return Clamp01(std::pow(dist / cfg.d_min, -cfg.c));
    }
    return 1.0;
}

}  // namespace

int main() {
    int k = 0;
    if (!(std::cin >> k)) {
        return 0;
    }

    std::vector<Config> configs(static_cast<std::size_t>(k));
    for (int i = 0; i < k; ++i) {
        long long d_min = 0, d_max = 0, r = 0;
        if (!(std::cin >> configs[i].modele >> d_min >> d_max >> r)) {
            return 0;
        }
        configs[i].d_min = static_cast<double>(d_min);
        configs[i].d_max = static_cast<double>(d_max);
        configs[i].c = static_cast<double>(r) / 100.0;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<long long> distances(static_cast<std::size_t>(n));
    for (int j = 0; j < n; ++j) {
        if (!(std::cin >> distances[j])) {
            return 0;
        }
    }

    for (int i = 0; i < k; ++i) {
        long long g_min = 0;
        long long g_max = 0;

        for (int j = 0; j < n; ++j) {
            const double gain = CalculerGain(configs[i], static_cast<double>(distances[j]));
            const long long g_m = std::llround(gain * 1000.0);

            if (j == 0 || g_m < g_min) {
                g_min = g_m;
            }
            if (j == 0 || g_m > g_max) {
                g_max = g_m;
            }

            std::printf("%d %lld %lld.%03lld\n",
                        i + 1, distances[j], g_m / 1000, g_m % 1000);
        }

        const long long ecart = (n == 0) ? 0 : (g_max - g_min);
        std::printf("%d ECART %lld.%03lld\n", i + 1, ecart / 1000, ecart % 1000);
    }

    return 0;
}
