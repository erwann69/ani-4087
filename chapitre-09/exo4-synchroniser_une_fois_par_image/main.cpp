#include <cstdint>
#include <iostream>

int main() {
    std::int64_t tCount = 0;
    if (!(std::cin >> tCount) || tCount < 0) {
        tCount = 0;
    }

    int current = 0;
    int changed = 0;
    int active = 0;
    int precedentP = 0;

    std::int64_t appuisReels = 0;
    std::int64_t saisies = 0;
    std::int64_t syncRefusees = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        int p = 0;
        int s = 0;
        int f = 0;
        std::cin >> p >> s >> f;

        if (p == 1 && precedentP == 0) {
            ++appuisReels;
        }
        precedentP = p;

        for (int appel = 0; appel < s; ++appel) {
            if (f == 0) {
                ++syncRefusees;
            } else {
                changed = (p != current) ? 1 : 0;
                current = p;
                active = 1;
            }
        }

        const bool saisit = (current == 1 && changed == 1);
        if (saisit) {
            ++saisies;
        }

        std::cout << t
                  << ' ' << current
                  << ' ' << changed
                  << ' ' << active
                  << ' ' << (saisit ? "SAISIT" : "-")
                  << '\n';
    }

    std::cout << "APPUIS REELS " << appuisReels << '\n';
    std::cout << "SAISIES " << saisies << '\n';
    std::cout << "SYNC REFUSEES " << syncRefusees << '\n';

    return 0;
}
