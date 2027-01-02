#include <cstdio>
#include <iostream>
#include <vector>

namespace {

long long CalculerAngle(long long v, long long ecoule) {
    long long angle = (v * ecoule) / 100;
    if (angle > 900) {
        angle = 900;
    }
    return angle;
}

}  // namespace

int main() {
    long long v = 0;
    long long n = 0;
    if (!(std::cin >> v >> n)) {
        return 0;
    }

    if (n == 0) {
        std::printf("ECARTS 0 SUR 0\n");
        std::printf("PREMIER_ECART AUCUN\n");
        return 0;
    }

    const std::size_t taille = static_cast<std::size_t>(n);
    std::vector<long long> t(taille);
    std::vector<long long> x(taille);
    std::vector<long long> a(taille);
    std::vector<long long> horloge(taille);

    for (std::size_t i = 0; i < taille; ++i) {
        if (!(std::cin >> t[i] >> x[i] >> a[i])) {
            return 0;
        }
    }

    for (std::size_t i = 0; i < taille; ++i) {
        if (!(std::cin >> horloge[i])) {
            return 0;
        }
    }

    bool ouverte = false;
    std::size_t idx_ouverture = 0;
    long long ecarts = 0;
    long long premier_ecart = 0;

    for (std::size_t i = 0; i < taille; ++i) {
        if (!ouverte && a[i] == 1) {
            ouverte = true;
            idx_ouverture = i;
        }

        long long a1 = 0;
        long long a2 = 0;
        if (ouverte) {
            const long long ecoule_enr = t[i] - t[idx_ouverture];
            const long long ecoule_hor = horloge[i] - horloge[idx_ouverture];
            a1 = CalculerAngle(v, ecoule_enr);
            a2 = CalculerAngle(v, ecoule_hor);
        }

        const bool egal = (a1 == a2);
        if (!egal) {
            ++ecarts;
            if (premier_ecart == 0) {
                premier_ecart = static_cast<long long>(i + 1);
            }
        }

        std::printf("%zu %lld ENREGISTRE %lld.%lld HORLOGE %lld.%lld %s\n",
                    i + 1,
                    x[i],
                    a1 / 10,
                    a1 % 10,
                    a2 / 10,
                    a2 % 10,
                    egal ? "EGAL" : "ECART");
    }

    std::printf("ECARTS %lld SUR %lld\n", ecarts, n);
    if (premier_ecart == 0) {
        std::printf("PREMIER_ECART AUCUN\n");
    } else {
        std::printf("PREMIER_ECART %lld\n", premier_ecart);
    }

    return 0;
}
