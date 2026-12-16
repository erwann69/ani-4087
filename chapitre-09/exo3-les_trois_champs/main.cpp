#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t tCount = 0;
    if (!(std::cin >> tCount) || tCount < 0) {
        tCount = 0;
    }

    std::string etats;
    if (tCount > 0) {
        std::cin >> etats;
    }

    int precedentCurrent = 0;
    std::int64_t appuis = 0;
    std::int64_t relaches = 0;
    std::int64_t fauxRelaches = 0;
    std::int64_t tenues = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        const std::size_t idx = static_cast<std::size_t>(t - 1);
        const char signe = (idx < etats.size()) ? etats[idx] : 'x';

        const int active = (signe == 'x') ? 0 : 1;
        const int current = (signe == '1') ? 1 : 0;
        const int changed = (current != precedentCurrent) ? 1 : 0;

        if (current == 1) {
            ++tenues;
            if (changed == 1) {
                ++appuis;
            }
        } else if (changed == 1) {
            ++relaches;
            if (active == 0) {
                ++fauxRelaches;
            }
        }

        precedentCurrent = current;

        std::cout << t
                  << ' ' << current
                  << ' ' << changed
                  << ' ' << active << '\n';
    }

    std::cout << "APPUIS " << appuis << '\n';
    std::cout << "RELACHES " << relaches << '\n';
    std::cout << "FAUX RELACHES " << fauxRelaches << '\n';
    std::cout << "TENUES " << tenues << '\n';

    return 0;
}
