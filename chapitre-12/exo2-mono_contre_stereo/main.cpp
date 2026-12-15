#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::int64_t mono = 0;
    std::int64_t stereo = 0;
    std::vector<std::string> tachesDoublantes;

    for (std::int64_t i = 0; i < n; ++i) {
        std::string nom;
        std::int64_t coutTache = 0;
        char type = 'U';
        std::cin >> nom >> coutTache >> type;

        mono += coutTache;
        if (type == 'V') {
            stereo += 2 * coutTache;
            tachesDoublantes.push_back(nom);
        } else {
            stereo += coutTache;
        }
    }

    const std::int64_t naif = 2 * mono;
    const std::int64_t economie = naif - stereo;

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';

    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        const std::int64_t rapport = static_cast<std::int64_t>(
            (static_cast<__int128>(stereo) * 100) / mono
        );
        std::cout << "RAPPORT " << rapport << '\n';
    }

    std::cout << "NAIF " << naif << '\n';
    std::cout << "ECONOMIE " << economie << '\n';

    std::cout << "DOUBLENT";
    if (tachesDoublantes.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : tachesDoublantes) {
            std::cout << ' ' << nom;
        }
    }
    std::cout << '\n';

    return 0;
}
