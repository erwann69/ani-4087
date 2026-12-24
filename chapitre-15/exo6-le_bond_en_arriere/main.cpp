#include <cstdio>

int main() {
    long long nb = 0;
    if (std::scanf("%lld", &nb) != 1) {
        return 0;
    }

    bool a_sans = false;
    long long dernier_sans_n = 0;
    long long dernier_sans_x = 0;
    long long bonds_sans = 0;
    long long recul_max_sans = 0;

    bool a_avec = false;
    long long dernier_avec_n = 0;
    long long dernier_avec_x = 0;
    long long bonds_avec = 0;
    long long recul_max_avec = 0;

    bool a_max = false;
    long long max_recu = 0;
    long long desordre = 0;
    long long jetes = 0;

    for (long long i = 1; i <= nb; ++i) {
        long long n = 0;
        long long x = 0;
        if (std::scanf("%lld %lld", &n, &x) != 2) {
            return 0;
        }

        if (a_max && n < max_recu) {
            ++desordre;
        }
        if (!a_max || n > max_recu) {
            max_recu = n;
            a_max = true;
        }

        if (a_sans) {
            if (n < dernier_sans_n) {
                ++bonds_sans;
            }
            if (x < dernier_sans_x) {
                const long long recul = dernier_sans_x - x;
                if (recul > recul_max_sans) {
                    recul_max_sans = recul;
                }
            }
        }
        dernier_sans_n = n;
        dernier_sans_x = x;
        a_sans = true;

        const bool applique_avec = !a_avec || (n >= dernier_avec_n);
        if (applique_avec) {
            if (a_avec) {
                if (n < dernier_avec_n) {
                    ++bonds_avec;
                }
                if (x < dernier_avec_x) {
                    const long long recul = dernier_avec_x - x;
                    if (recul > recul_max_avec) {
                        recul_max_avec = recul;
                    }
                }
            }
            dernier_avec_n = n;
            dernier_avec_x = x;
            a_avec = true;
            std::printf("%lld %lld SANS %lld AVEC %lld\n", i, n, x, x);
        } else {
            ++jetes;
            std::printf("%lld %lld SANS %lld AVEC JETE\n", i, n, x);
        }
    }

    std::printf("BONDS SANS %lld AVEC %lld\n", bonds_sans, bonds_avec);
    std::printf("RECUL_MAX SANS %lld AVEC %lld\n", recul_max_sans, recul_max_avec);
    std::printf("DESORDRE %lld SUR %lld\n", desordre, nb);
    std::printf("JETES %lld\n", jetes);
    return 0;
}
