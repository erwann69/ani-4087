#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

std::int64_t divPlancher(std::int64_t a, std::int64_t b) {
    std::int64_t q = a / b;
    const std::int64_t r = a % b;
    if ((r != 0) && ((r < 0) != (b < 0))) {
        --q;
    }
    return q;
}

int main() {
    std::int64_t b = 0;
    std::int64_t l = 1;
    std::int64_t n = 0;
    if (!(std::cin >> b >> l >> n)) {
        return 0;
    }

    if (n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    const std::size_t nbImages = static_cast<std::size_t>(n);
    std::vector<std::int64_t> temps(nbImages);
    std::int64_t somme = 0;
    std::int64_t horsBudget = 0;

    std::int64_t meilleureSerie = 0;
    std::size_t meilleurDebut = 0;
    std::int64_t serieCourante = 0;
    std::size_t debutCourant = 0;

    for (std::size_t i = 0; i < nbImages; ++i) {
        std::cin >> temps[i];
        somme += temps[i];

        if (temps[i] > b) {
            ++horsBudget;
            if (serieCourante == 0) {
                debutCourant = i + 1;
            }
            ++serieCourante;
            if (serieCourante > meilleureSerie) {
                meilleureSerie = serieCourante;
                meilleurDebut = debutCourant;
            }
        } else {
            serieCourante = 0;
        }
    }

    std::vector<std::int64_t> tries = temps;
    std::sort(tries.begin(), tries.end());

    const std::int64_t moyenne = somme / n;
    const std::int64_t mediane = tries[(nbImages - 1) / 2];
    const std::int64_t minimum = tries.front();
    const std::int64_t maximum = tries.back();
    const std::int64_t pourMille = static_cast<std::int64_t>(
        (static_cast<__int128>(horsBudget) * 1000) / n
    );

    std::cout << "MOYENNE " << moyenne << '\n';
    std::cout << "MEDIANE " << mediane << '\n';
    std::cout << "MAX " << maximum << '\n';
    std::cout << "HORS_BUDGET " << horsBudget << '\n';
    std::cout << "POUR_MILLE " << pourMille << '\n';

    const std::int64_t debutClasse = divPlancher(minimum, l) * l;
    const std::int64_t finClasse = divPlancher(maximum, l) * l;

    for (std::int64_t a = debutClasse; a <= finClasse; a += l) {
        std::int64_t compte = 0;
        for (const std::int64_t t : tries) {
            if (t >= a && t < a + l) {
                ++compte;
            }
        }
        std::cout << "HISTO " << a << ' ' << compte << '\n';
    }

    if (horsBudget == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << meilleureSerie << " DEBUT " << meilleurDebut << '\n';
    }

    return 0;
}
