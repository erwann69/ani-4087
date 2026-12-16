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
    bool tenuAvec = false;
    bool tenuSans = false;
    bool tombeSans = false;

    std::int64_t prisesAvec = 0;
    std::int64_t prisesSans = 0;
    std::int64_t chutesSans = 0;
    std::int64_t coincesAvec = 0;
    std::int64_t differences = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        const std::size_t idx = static_cast<std::size_t>(t - 1);
        const char signe = (idx < etats.size()) ? etats[idx] : 'x';

        const int active = (signe == 'x') ? 0 : 1;
        const int current = (signe == '1') ? 1 : 0;
        const int changed = (current != precedentCurrent) ? 1 : 0;

        if (active == 1) {
            if (current == 1 && changed == 1) {
                tenuAvec = true;
                ++prisesAvec;
            } else if (current == 0 && changed == 1) {
                tenuAvec = false;
            }
        }

        if (current == 1 && changed == 1) {
            if (!tombeSans) {
                tenuSans = true;
                ++prisesSans;
            }
        } else if (current == 0 && changed == 1) {
            if (tenuSans) {
                tenuSans = false;
                if (active == 0) {
                    tombeSans = true;
                    ++chutesSans;
                }
            }
        }

        if (signe == '0' && tenuAvec) {
            ++coincesAvec;
        }
        if (tenuAvec != tenuSans) {
            ++differences;
        }

        precedentCurrent = current;

        std::cout << t
                  << ' ' << (tenuAvec ? "TENU" : "LIBRE")
                  << ' ' << (tenuSans ? "TENU" : "LIBRE")
                  << '\n';
    }

    std::cout << "PRISES AVEC " << prisesAvec << '\n';
    std::cout << "PRISES SANS " << prisesSans << '\n';
    std::cout << "CHUTES SANS " << chutesSans << '\n';
    std::cout << "COINCES AVEC " << coincesAvec << '\n';
    std::cout << "DIFFERENCES " << differences << '\n';

    return 0;
}
