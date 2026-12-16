#include <array>
#include <cstdint>
#include <iostream>
#include <set>
#include <string>

int main() {
    std::uint64_t n = 0;
    std::int64_t nbOrdres = 0;
    if (!(std::cin >> n >> nbOrdres)) {
        return 0;
    }

    if (n == 0) {
        n = 1;
    }
    if (n > 4) {
        n = 4;
    }
    if (nbOrdres < 0) {
        nbOrdres = 0;
    }

    std::array<std::uint64_t, 4> chaine{};
    std::set<std::uint64_t> texturesVivantes;

    std::int64_t mortes = 0;
    std::int64_t larges = 0;
    const std::uint64_t max32Bits = 4294967295ULL;

    for (std::int64_t step = 0; step < nbOrdres; ++step) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree") {
            std::uint64_t h = 0;
            std::cin >> h;
            texturesVivantes.insert(h);
        } else if (ordre == "detruit") {
            std::uint64_t h = 0;
            std::cin >> h;
            texturesVivantes.erase(h);
        } else if (ordre == "set") {
            std::uint64_t idx = 0;
            std::uint64_t h = 0;
            std::cin >> idx >> h;

            if (idx >= n) {
                std::cout << "SET IGNORE " << idx << '\n';
            } else {
                chaine[static_cast<std::size_t>(idx)] = h;
                if (h > max32Bits) {
                    ++larges;
                }
            }
        } else if (ordre == "get") {
            std::uint64_t idx = 0;
            std::cin >> idx;

            std::uint64_t h = 0;
            if (idx < n) {
                h = chaine[static_cast<std::size_t>(idx)];
            }

            if (h == 0) {
                std::cout << "GET " << idx << " 0 VIDE\n";
            } else if (texturesVivantes.find(h) != texturesVivantes.end()) {
                std::cout << "GET " << idx << ' ' << h << " VIVANTE\n";
            } else {
                std::cout << "GET " << idx << ' ' << h << " MORTE\n";
                ++mortes;
            }
        }
    }

    std::cout << "MORTES " << mortes << '\n';
    std::cout << "LARGES " << larges << '\n';

    return 0;
}
