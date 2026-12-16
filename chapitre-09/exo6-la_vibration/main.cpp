#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::int64_t bonnes = 0;
    std::int64_t longues = 0;
    std::int64_t muettes = 0;
    std::int64_t temps = 0;

    for (std::int64_t i = 1; i <= n; ++i) {
        std::int64_t a = 0;
        std::int64_t d = 0;
        std::int64_t f = 0;
        std::cin >> a >> d >> f;

        std::int64_t amp = a;
        if (amp < 0) {
            amp = 0;
        } else if (amp > 100) {
            amp = 100;
        }

        std::string texteDuree;
        if (d > 0) {
            texteDuree = std::to_string(d);
            temps += d;
        } else {
            texteDuree = "MIN";
        }

        std::string texteFreq;
        if (f > 0) {
            texteFreq = std::to_string(f);
        } else {
            texteFreq = "DEFAUT";
        }

        std::string verdict;
        if (amp == 0) {
            verdict = "MUETTE";
            ++muettes;
        } else if (d < 50) {
            verdict = "BREVE";
        } else if (d <= 200) {
            verdict = "BONNE";
            ++bonnes;
        } else {
            verdict = "LONGUE";
            ++longues;
        }

        std::cout << i
                  << ' ' << amp
                  << ' ' << texteDuree
                  << ' ' << texteFreq
                  << ' ' << verdict << '\n';
    }

    std::cout << "BONNES " << bonnes << '\n';
    std::cout << "LONGUES " << longues << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "TEMPS " << temps << '\n';

    return 0;
}
