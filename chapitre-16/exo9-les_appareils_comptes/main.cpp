#include <cctype>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

std::string RetirerCouleurs(const std::string& ligne) {
    std::string res;
    res.reserve(ligne.size());
    std::size_t i = 0;
    while (i < ligne.size()) {
        const bool debut_seq = (i + 2 < ligne.size() && ligne[i] == '^' &&
                                ligne[i + 1] == '[' && ligne[i + 2] == '[');
        if (debut_seq) {
            std::size_t j = i + 3;
            while (j < ligne.size()) {
                const unsigned char ch = static_cast<unsigned char>(ligne[j]);
                if (!std::isdigit(ch) && ch != ';') {
                    break;
                }
                ++j;
            }
            if (j < ligne.size() && ligne[j] == 'm') {
                i = j + 1;
                continue;
            }
        }
        res.push_back(ligne[i]);
        ++i;
    }
    return res;
}

std::vector<std::string> DecouperChamps(const std::string& ligne) {
    std::vector<std::string> champs;
    std::istringstream iss(ligne);
    std::string mot;
    while (iss >> mot) {
        champs.push_back(mot);
    }
    return champs;
}

bool EstSerie(const std::string& s) {
    if (s.empty()) {
        return false;
    }

    const std::size_t deux_points = s.find(':');
    const std::string base =
        (deux_points == std::string::npos) ? s : s.substr(0, deux_points);

    if (base.empty()) {
        return false;
    }

    bool a_alnum = false;
    for (unsigned char c : base) {
        if (std::isalnum(c)) {
            a_alnum = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }
    if (!a_alnum) {
        return false;
    }

    if (deux_points != std::string::npos) {
        const std::string port = s.substr(deux_points + 1);
        if (port.empty()) {
            return false;
        }
        for (unsigned char c : port) {
            if (!std::isdigit(c)) {
                return false;
            }
        }
    }

    return true;
}

}  // namespace

int main() {
    std::vector<Appareil> appareils;
    bool apres_serial = false;
    std::string ligne;

    while (std::getline(std::cin, ligne)) {
        const std::string propre = RetirerCouleurs(ligne);
        const std::vector<std::string> champs = DecouperChamps(propre);
        if (champs.empty()) {
            continue;
        }

        if (!apres_serial) {
            if (champs[0] == "SERIAL") {
                apres_serial = true;
            }
            continue;
        }

        if (champs.size() >= 4 && EstSerie(champs[0])) {
            appareils.push_back({champs[0], champs[1], champs.back()});
        }
    }

    long long prets = 0;
    bool non_autorise = false;
    bool hors_ligne = false;
    std::string premiere_serie;
    std::string premiere_abi;
    bool abi_melangees = false;

    for (std::size_t i = 0; i < appareils.size(); ++i) {
        const Appareil& a = appareils[i];
        std::printf("%zu %s %s\n", i + 1, a.serie.c_str(), a.etat.c_str());

        if (a.etat == "device") {
            if (prets == 0) {
                premiere_serie = a.serie;
                premiere_abi = a.abi;
            } else if (a.abi != premiere_abi) {
                abi_melangees = true;
            }
            ++prets;
        } else if (a.etat == "unauthorized") {
            non_autorise = true;
        } else if (a.etat == "offline") {
            hors_ligne = true;
        }
    }

    std::printf("APPAREILS %zu PRETS %lld\n", appareils.size(), prets);

    if (prets == 0) {
        if (non_autorise) {
            std::printf("NON_AUTORISE\n");
        } else if (hors_ligne) {
            std::printf("HORS_LIGNE\n");
        } else {
            std::printf("AUCUN\n");
        }
    } else if (abi_melangees) {
        std::printf("ABI_MELANGEES\n");
    } else {
        std::printf("CIBLE %s %s\n", premiere_serie.c_str(), premiere_abi.c_str());
    }

    return 0;
}
