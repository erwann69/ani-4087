#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t n = 0;
    std::int64_t tCount = 0;
    if (!(std::cin >> n >> tCount)) {
        return 0;
    }

    if (n <= 0 || n > 4) {
        std::cout << "CHAINE REFUSEE\n";
        return 0;
    }

    std::string etats;
    if (tCount > 0) {
        std::cin >> etats;
    }

    std::int64_t prochaine = 0;
    std::int64_t fins = 0;
    std::int64_t rendues = 0;
    std::int64_t sautees = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        ++fins;
        const std::int64_t lacet = t - 1;
        const std::size_t idx = static_cast<std::size_t>(t - 1);

        if (idx < etats.size() && etats[idx] == '1') {
            ++rendues;
            std::cout << t << " OUI 1 " << lacet << ' ' << prochaine << '\n';
            prochaine = (prochaine + 1) % n;
        } else {
            ++sautees;
            std::cout << t << " NON 0\n";
        }
    }

    std::cout << "FINS " << fins << '\n';
    std::cout << "RENDUES " << rendues << '\n';
    std::cout << "SAUTEES " << sautees << '\n';
    std::cout << "PROCHAINE " << prochaine << '\n';

    return 0;
}
