#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::int64_t muettes = 0;

    for (std::int64_t i = 1; i <= n; ++i) {
        std::string fin;
        std::int64_t g = 0;
        std::int64_t d = 0;
        std::string instant;
        std::string pose;
        std::string espace;
        std::cin >> fin >> g >> d >> instant >> pose >> espace;

        std::vector<std::string> symptomes;
        if (fin == "JAMAIS") {
            symptomes.push_back("FIGE");
        } else if (fin == "SI_RENDU") {
            symptomes.push_back("NE_REPART_PAS");
        }

        if (g == 0) {
            symptomes.push_back("OEIL_NOIR_G");
        }
        if (d == 0) {
            symptomes.push_back("OEIL_NOIR_D");
        }
        if (instant == "N") {
            symptomes.push_back("TREMBLE");
        }
        if (pose == "F") {
            symptomes.push_back("DE_TRAVERS");
        }
        if (espace == "L") {
            symptomes.push_back("DECALE");
        }

        std::cout << i << " CASQUE";
        if (symptomes.empty()) {
            std::cout << " AUCUN\n";
        } else {
            for (const std::string& s : symptomes) {
                std::cout << ' ' << s;
            }
            std::cout << '\n';
        }

        const bool simulateurDit = (fin != "TOUJOURS") || (g == 0) || (d == 0);
        if (simulateurDit) {
            std::cout << i << " SIMULATEUR DIT\n";
        } else {
            std::cout << i << " SIMULATEUR MUET\n";
            if (!symptomes.empty()) {
                ++muettes;
            }
        }
    }

    std::cout << "MUETTES " << muettes << '\n';

    return 0;
}
