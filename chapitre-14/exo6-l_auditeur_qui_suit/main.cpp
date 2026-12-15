#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>

int main() {
    long long hx = 0, hy = 0, hz = 0;
    if (!(std::cin >> hx >> hy >> hz)) {
        return 0;
    }

    long long sx = 0, sy = 0, sz = 0;
    if (!(std::cin >> sx >> sy >> sz)) {
        return 0;
    }

    std::string mode;
    if (!(std::cin >> mode)) {
        return 0;
    }

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::printf("DIFFERENTES 0\n");
        return 0;
    }

    const double vx = static_cast<double>(sx - hx) / 100.0;
    const double vy = static_cast<double>(sy - hy) / 100.0;
    const double vz = static_cast<double>(sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool meme_position = (hx == sx && hy == sy && hz == sz);
    const double pi = std::acos(-1.0);
    const bool figee = (mode == "FIGEE");

    long long premier_lacet = 0;
    std::set<std::pair<long long, long long>> couples;

    for (long long i = 0; i < n; ++i) {
        long long lacet = 0;
        if (!(std::cin >> lacet)) {
            return 0;
        }
        if (i == 0) {
            premier_lacet = lacet;
        }

        const long long lacet_util = figee ? premier_lacet : lacet;
        double g = 1.0;
        double d = 1.0;

        if (!meme_position) {
            const double rad = static_cast<double>(lacet_util) * pi / 180.0;
            const double cos_l = std::cos(rad);
            const double sin_l = std::sin(rad);
            const double c = (vx * cos_l - vz * sin_l) / dist;
            const double att = (dist > 1.0) ? (1.0 / dist) : 1.0;
            g = att * (1.0 - c) * 0.5;
            d = att * (1.0 + c) * 0.5;
        }

        const char* cote = "INCERTAIN";
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        }

        const long long g_m = std::llround(g * 1000.0);
        const long long d_m = std::llround(d * 1000.0);
        couples.insert({g_m, d_m});

        std::printf("%lld %lld.%03lld %lld.%03lld %s\n",
                    lacet, g_m / 1000, g_m % 1000,
                    d_m / 1000, d_m % 1000, cote);
    }

    std::printf("DIFFERENTES %zu\n", couples.size());
    return 0;
}
