#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long d = 0;
    long long a_seuil = 0;
    long long r_seuil = 0;
    long long l_seuil = 0;
    if (!(std::cin >> d >> a_seuil >> r_seuil >> l_seuil)) {
        return 0;
    }

    long long p = 0;
    if (!(std::cin >> p)) {
        return 0;
    }

    long long penibles = 0;
    const long long seuil_accel = a_seuil * d;

    for (long long idx = 0; idx < p; ++idx) {
        std::string nom;
        long long n = 0;
        if (!(std::cin >> nom >> n)) {
            return 0;
        }

        const std::size_t taille = static_cast<std::size_t>(n);
        std::vector<long long> vitesses(taille);
        std::vector<long long> rotations(taille);

        for (std::size_t i = 0; i < taille; ++i) {
            if (!(std::cin >> vitesses[i])) {
                return 0;
            }
        }
        for (std::size_t i = 0; i < taille; ++i) {
            if (!(std::cin >> rotations[i])) {
                return 0;
            }
        }

        long long nb_conflit = 0;
        long long suite = 0;
        long long plus_long = 0;
        long long nb_accel = 0;
        long long nb_tourne = 0;

        for (std::size_t i = 0; i < taille; ++i) {
            bool accelere = false;
            if (i > 0) {
                const long long dv = std::llabs(vitesses[i] - vitesses[i - 1]);
                if (dv * 1000 > seuil_accel) {
                    accelere = true;
                }
            }

            const bool tourne = (std::llabs(rotations[i]) > r_seuil);

            if (accelere) {
                ++nb_accel;
            }
            if (tourne) {
                ++nb_tourne;
            }

            if (accelere || tourne) {
                ++nb_conflit;
                ++suite;
                if (suite > plus_long) {
                    plus_long = suite;
                }
            } else {
                suite = 0;
            }
        }

        const long long c_ms = nb_conflit * d;
        const long long p_ms = plus_long * d;
        const bool est_penible = (p_ms > l_seuil);
        if (est_penible) {
            ++penibles;
        }

        std::printf("%s CONFLIT %lld PLUS_LONG %lld ACCELERE %lld TOURNE %lld VERDICT %s\n",
                    nom.c_str(),
                    c_ms,
                    p_ms,
                    nb_accel,
                    nb_tourne,
                    est_penible ? "PENIBLE" : "SUPPORTABLE");
    }

    std::printf("PENIBLES %lld SUR %lld\n", penibles, p);
    return 0;
}
