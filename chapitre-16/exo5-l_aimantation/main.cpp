#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Mur {
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

long long Aimanter(long long v, long long pas) {
    const long long signe = (v < 0) ? -1 : 1;
    const long long a = (v < 0) ? -v : v;
    long long q = a / pas;
    const long long r = a % pas;
    if (2 * r >= pas) {
        ++q;
    }
    return signe * q * pas;
}

long long RacineEntiere(long long n) {
    if (n <= 0) {
        return 0;
    }
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while ((r + 1) * (r + 1) <= n) {
        ++r;
    }
    while (r * r > n) {
        --r;
    }
    return r;
}

}  // namespace

int main() {
    long long pas = 0;
    long long n = 0;
    if (!(std::cin >> pas >> n)) {
        return 0;
    }

    std::vector<Mur> murs(static_cast<std::size_t>(n));
    for (long long i = 0; i < n; ++i) {
        std::string mode;
        Mur& m = murs[static_cast<std::size_t>(i)];
        if (!(std::cin >> mode >> m.x1 >> m.z1 >> m.x2 >> m.z2)) {
            return 0;
        }

        if (mode == "AIMANTE") {
            m.x1 = Aimanter(m.x1, pas);
            m.z1 = Aimanter(m.z1, pas);
            m.x2 = Aimanter(m.x2, pas);
            m.z2 = Aimanter(m.z2, pas);
        }

        std::printf("%lld %lld %lld %lld %lld\n",
                    i + 1, m.x1, m.z1, m.x2, m.z2);
    }

    long long joints_ok = 0;
    long long fente_max = 0;

    for (long long i = 0; i < n; ++i) {
        const Mur& courant = murs[static_cast<std::size_t>(i)];
        const Mur& suivant = murs[static_cast<std::size_t>((i + 1) % n)];

        const long long ex = suivant.x1 - courant.x2;
        const long long ez = suivant.z1 - courant.z2;

        if (ex == 0 && ez == 0) {
            ++joints_ok;
        } else {
            const long long fente = RacineEntiere(ex * ex + ez * ez);
            if (fente > fente_max) {
                fente_max = fente;
            }
        }
    }

    std::printf("JOINTS %lld SUR %lld\n", joints_ok, n);
    std::printf("FENTE_MAX %lld\n", fente_max);
    return 0;
}
