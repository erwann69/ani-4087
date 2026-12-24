#include <algorithm>
#include <cmath>
#include <cstdio>

int main() {
    long long b = 0;
    long long d = 0;
    long long w = 0;
    if (std::scanf("%lld %lld %lld", &b, &d, &w) != 3) {
        return 0;
    }

    long long t1 = 0;
    long long x1 = 0;
    long long t2 = 0;
    long long x2 = 0;
    if (std::scanf("%lld %lld %lld %lld", &t1, &x1, &t2, &x2) != 4) {
        return 0;
    }

    long long m = 0;
    if (std::scanf("%lld", &m) != 1) {
        return 0;
    }

    const double v = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);
    long long dehors_sans = 0;
    long long dehors_avec = 0;

    for (long long i = 0; i < m; ++i) {
        long long u = 0;
        if (std::scanf("%lld", &u) != 1) {
            return 0;
        }

        const long long e = u - t2;
        const long long x_sans = std::llround(static_cast<double>(x2) + v * static_cast<double>(e));
        const bool out_sans = std::llabs(x_sans) > w;
        if (out_sans) {
            ++dehors_sans;
        }
        const char* etat_sans = out_sans ? "DEHORS" : "DEDANS";

        if (e > d) {
            std::printf("%lld SANS %lld %s AVEC ABSENT\n", u, x_sans, etat_sans);
        } else {
            const long long e_borne = std::min(e, b);
            const long long x_avec = std::llround(
                static_cast<double>(x2) + v * static_cast<double>(e_borne));
            const bool out_avec = std::llabs(x_avec) > w;
            if (out_avec) {
                ++dehors_avec;
            }
            const char* etat_avec = out_avec ? "DEHORS" : "DEDANS";
            std::printf("%lld SANS %lld %s AVEC %lld %s\n",
                        u, x_sans, etat_sans, x_avec, etat_avec);
        }
    }

    std::printf("DEHORS SANS %lld AVEC %lld\n", dehors_sans, dehors_avec);
    return 0;
}
