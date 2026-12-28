#include <cctype>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

std::string NormaliserChemin(const std::string& chemin) {
    std::string res;
    res.reserve(chemin.size());
    for (unsigned char c : chemin) {
        if (c == '\\') {
            res.push_back('/');
        } else {
            res.push_back(static_cast<char>(std::tolower(c)));
        }
    }
    while (!res.empty() && res.back() == '/') {
        res.pop_back();
    }
    return res;
}

}  // namespace

int main() {
    long long nb_scenarios = 0;
    if (!(std::cin >> nb_scenarios)) {
        return 0;
    }

    if (nb_scenarios == 0) {
        std::printf("AUCUN\n");
        return 0;
    }

    const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};

    for (long long s = 1; s <= nb_scenarios; ++s) {
        std::string config;
        std::string depot;
        std::string cle;
        std::string journal;
        long long d = 0;

        if (!(std::cin >> config >> depot >> cle >> journal >> d)) {
            return 0;
        }

        std::vector<Appareil> appareils(static_cast<std::size_t>(d));
        for (long long i = 0; i < d; ++i) {
            Appareil& a = appareils[static_cast<std::size_t>(i)];
            if (!(std::cin >> a.serie >> a.etat >> a.abi)) {
                return 0;
            }
        }

        std::string mode;
        if (!(std::cin >> mode)) {
            return 0;
        }

        int codes[4] = {0, 0, 0, 0};
        if (mode == "POUR_DE_VRAI") {
            for (int i = 0; i < 4; ++i) {
                if (!(std::cin >> codes[i])) {
                    return 0;
                }
            }
        }

        if (config != "Release") {
            std::printf("%lld ARRET CONFIGURATION\n", s);
            continue;
        }
        std::printf("%lld OK CONFIGURATION\n", s);

        if (cle == "AUCUNE") {
            std::printf("%lld ARRET CLE_ABSENTE\n", s);
            continue;
        }

        const std::string depot_norm = NormaliserChemin(depot);
        const std::string cle_norm = NormaliserChemin(cle);
        const std::string prefixe = depot_norm + "/";
        if (cle_norm.compare(0, prefixe.size(), prefixe) == 0) {
            std::printf("%lld ARRET CLE_DANS_LE_DEPOT\n", s);
            continue;
        }
        std::printf("%lld OK CLE\n", s);

        if (journal == "OUI") {
            std::printf("%lld OK JOURNAL\n", s);
        } else {
            std::printf("%lld REMARQUE JOURNAL\n", s);
        }

        long long prets = 0;
        bool non_autorise = false;
        bool hors_ligne = false;
        std::string abi_commune;
        bool abi_melangees = false;

        for (const Appareil& a : appareils) {
            if (a.etat == "device") {
                if (prets == 0) {
                    abi_commune = a.abi;
                } else if (a.abi != abi_commune) {
                    abi_melangees = true;
                }
                ++prets;
            } else if (a.etat == "unauthorized") {
                non_autorise = true;
            } else if (a.etat == "offline") {
                hors_ligne = true;
            }
        }

        if (prets == 0) {
            if (non_autorise) {
                std::printf("%lld ARRET NON_AUTORISE\n", s);
            } else if (hors_ligne) {
                std::printf("%lld ARRET HORS_LIGNE\n", s);
            } else {
                std::printf("%lld ARRET AUCUN_APPAREIL\n", s);
            }
            continue;
        }
        std::printf("%lld OK APPAREILS %lld\n", s, prets);

        if (abi_melangees) {
            std::printf("%lld ARRET ABI_MELANGEES\n", s);
            continue;
        }
        std::printf("%lld OK ABI %s\n", s, abi_commune.c_str());

        std::printf("%lld TOUT_PASSE\n", s);

        if (mode == "VERIFIER") {
            std::printf("%lld RIEN_FAIT\n", s);
            continue;
        }

        bool echec = false;
        for (int i = 0; i < 4; ++i) {
            if (codes[i] == 0) {
                std::printf("%lld FAIT %s\n", s, etapes[i]);
            } else {
                std::printf("%lld ECHEC %s\n", s, etapes[i]);
                echec = true;
                break;
            }
        }

        if (!echec) {
            std::printf("%lld LIVRE\n", s);
        }
    }

    return 0;
}
