#include <cstdio>
#include <iostream>
#include <string>

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    bool a_meilleur = false;
    std::string meilleur_nom = "AUCUN";
    long long meilleur_gain = 0;

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long o = 0;
        long long c = 0;
        long long p = 0;
        long long f = 0;
        long long g = 0;
        if (!(std::cin >> nom >> o >> c >> p >> f >> g)) {
            return 0;
        }

        const long long ordres2 = 2 * o;
        const long long cpu2 = p + 2 * o * c;
        const long long gpu = f + 2 * g;
        const long long m2 = (cpu2 > gpu) ? cpu2 : gpu;

        const long long ordres1 = o;
        const long long cpu1 = p + o * c;
        const long long m1 = (cpu1 > gpu) ? cpu1 : gpu;

        const long long h = m2 - m1;
        const long long q = (200 * h + m2) / (2 * m2);

        const char* limite = "EGAL";
        if (cpu2 > gpu) {
            limite = "PROCESSEUR";
        } else if (cpu2 < gpu) {
            limite = "CARTE";
        }

        if (!a_meilleur || h > meilleur_gain) {
            a_meilleur = true;
            meilleur_nom = nom;
            meilleur_gain = h;
        }

        std::printf("%s DEUX_PASSES ORDRES %lld CPU %lld GPU %lld IMAGE %lld\n",
                    nom.c_str(), ordres2, cpu2, gpu, m2);
        std::printf("%s UNE_PASSE ORDRES %lld CPU %lld GPU %lld IMAGE %lld\n",
                    nom.c_str(), ordres1, cpu1, gpu, m1);
        std::printf("%s GAIN %lld POURCENT %lld LIMITE %s\n",
                    nom.c_str(), h, q, limite);
    }

    std::printf("MEILLEUR_GAIN %s\n", meilleur_nom.c_str());
    return 0;
}
