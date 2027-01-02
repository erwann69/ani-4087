#include <cstdio>
#include <iostream>
#include <string>

int main() {
    long long r = 0;
    long long s = 0;
    if (!(std::cin >> r >> s)) {
        return 0;
    }

    long long k = 0;
    if (!(std::cin >> k)) {
        return 0;
    }

    bool a_meilleur = false;
    std::string meilleur_nom = "AUCUN";
    long long meilleur_o = 0;
    long long meilleur_e = 0;

    for (long long i = 0; i < k; ++i) {
        std::string nom;
        long long bp = 0;
        long long bq = 0;
        if (!(std::cin >> nom >> bp >> bq)) {
            return 0;
        }

        const long long bits_pos = 3 * bp;
        long long bits_quat = 0;
        if (bq == 32) {
            bits_quat = 128;
        } else {
            bits_quat = 2 + 3 * bq;
        }

        const long long b = bits_pos + bits_quat;
        const long long o = (b + 7) / 8;
        const long long f_cent = (5600 + o) / (2 * o);

        long long e = 0;
        if (bp != 32) {
            const long long n = (1LL << bp) - 1;
            const long long num = 1000 * r;
            e = num / n;
            if (num % n != 0) {
                ++e;
            }
        }

        const char* verdict = "OK";
        if (3 * o > 28) {
            verdict = "TROP_GROS";
        } else if (e > s) {
            verdict = "PERCEPTIBLE";
        } else {
            if (!a_meilleur || o < meilleur_o || (o == meilleur_o && e < meilleur_e)) {
                a_meilleur = true;
                meilleur_nom = nom;
                meilleur_o = o;
                meilleur_e = e;
            }
        }

        std::printf("%s BITS %lld OCTETS %lld FACTEUR %lld.%02lld ERREUR %lld %s\n",
                    nom.c_str(), b, o, f_cent / 100, f_cent % 100, e, verdict);
    }

    std::printf("MEILLEUR %s\n", meilleur_nom.c_str());
    return 0;
}
