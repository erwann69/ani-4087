
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::string modeFin;
    std::int64_t tCount = 0;
    if (!(std::cin >> modeFin >> tCount)) {
        return 0;
    }

    std::string signaux;
    if (tCount > 0) {
        std::cin >> signaux;
    }

    bool trameOuverte = false;
    std::int64_t rendues = 0;
    std::int64_t perdues = 0;
    std::int64_t erreurs = 0;
    std::int64_t premierRefus = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        const std::size_t idx = static_cast<std::size_t>(t - 1);
        const char signe = (idx < signaux.size()) ? signaux[idx] : '0';

        bool rendre = false;
        std::string resWait;
        if (trameOuverte) {
            resWait = "REFUSE";
            ++erreurs;
            if (premierRefus == 0) {
                premierRefus = t;
            }
        } else {
            resWait = "OK";
            rendre = (signe == '1');
        }

        std::string resBegin;
        if (trameOuverte) {
            resBegin = "REFUSE";
            ++erreurs;
        } else {
            resBegin = "OK";
            trameOuverte = true;
        }

        std::string resRendu;
        if (rendre) {
            resRendu = "OUI";
            ++rendues;
        } else {
            resRendu = "NON";
            if (signe == '1') {
                ++perdues;
            }
        }

        std::string resEnd = "-";
        const bool appelerEnd = (modeFin == "TOUJOURS") || (modeFin == "SAUTE" && rendre);
        if (appelerEnd) {
            if (trameOuverte) {
                resEnd = "OK";
                trameOuverte = false;
            } else {
                resEnd = "REFUSE";
                ++erreurs;
            }
        }

        std::cout << t
                  << ' ' << resWait
                  << ' ' << resBegin
                  << ' ' << resRendu
                  << ' ' << resEnd << '\n';
    }

    std::cout << "RENDUES " << rendues << '\n';
    std::cout << "PERDUES " << perdues << '\n';
    std::cout << "ERREURS " << erreurs << '\n';

    if (premierRefus == 0) {
        std::cout << "PREMIER REFUS AUCUN\n";
    } else {
        std::cout << "PREMIER REFUS " << premierRefus << '\n';
    }

    return 0;
}
