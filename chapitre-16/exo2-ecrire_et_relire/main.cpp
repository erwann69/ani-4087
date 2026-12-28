#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

struct Resultat {
    std::string texte;
    const char* valeur;
    const char* fichier;
    bool perdu;
    bool different;
};

Resultat TesterPrecision(float v, int k) {
    char t1[64] = {0};
    std::snprintf(t1, sizeof(t1), "%.*g", k, static_cast<double>(v));

    const float r = std::strtof(t1, nullptr);

    char t2[64] = {0};
    std::snprintf(t2, sizeof(t2), "%.*g", k, static_cast<double>(r));

    const bool perdu = (r != v);
    const bool different = (std::strcmp(t1, t2) != 0);

    return {
        t1,
        perdu ? "PERDU" : "GARDE",
        different ? "DIFFERENT" : "MEME",
        perdu,
        different
    };
}

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long six_perdus = 0;
    long long six_diff = 0;
    long long neuf_perdus = 0;
    long long neuf_diff = 0;

    for (long long i = 1; i <= n; ++i) {
        std::string ligne;
        if (!(std::cin >> ligne)) {
            return 0;
        }

        const float v = std::strtof(ligne.c_str(), nullptr);
        const Resultat r6 = TesterPrecision(v, 6);
        const Resultat r9 = TesterPrecision(v, 9);

        if (r6.perdu) {
            ++six_perdus;
        }
        if (r6.different) {
            ++six_diff;
        }
        if (r9.perdu) {
            ++neuf_perdus;
        }
        if (r9.different) {
            ++neuf_diff;
        }

        std::printf("%lld %s %s %s %s %s %s\n",
                    i, r6.texte.c_str(), r6.valeur, r6.fichier,
                    r9.texte.c_str(), r9.valeur, r9.fichier);
    }

    std::printf("SIX PERDUS %lld DIFFERENTS %lld\n", six_perdus, six_diff);
    std::printf("NEUF PERDUS %lld DIFFERENTS %lld\n", neuf_perdus, neuf_diff);
    return 0;
}
