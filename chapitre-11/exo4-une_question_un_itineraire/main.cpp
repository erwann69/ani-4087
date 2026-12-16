#include <cstdint>
#include <iostream>
#include <string>

std::string lireLignePropre() {
    std::string ligne;
    if (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
    }
    return ligne;
}

bool estCheminAbsolu(const std::string& valeur) {
    if (valeur[0] == '\\' || valeur[0] == '/') {
        return true;
    }
    return valeur.size() >= 2 && valeur[1] == ':';
}

int main() {
    const std::string ligneK = lireLignePropre();
    if (ligneK.empty()) {
        return 0;
    }

    const std::int64_t k = std::stoll(ligneK);
    const std::string cleRecherchee = "\"library_path\"";

    for (std::int64_t i = 1; i <= k; ++i) {
        const std::string manifeste = lireLignePropre();
        const std::string ligneL = lireLignePropre();
        const std::int64_t l = ligneL.empty() ? 0 : std::stoll(ligneL);

        std::string texte;
        for (std::int64_t j = 0; j < l; ++j) {
            texte += lireLignePropre();
            texte += '\n';
        }

        if (manifeste == "-") {
            std::cout << i << " REGISTRE AUCUN\n";
            continue;
        }

        std::cout << i << " MANIFESTE " << manifeste << '\n';

        if (l == -1) {
            std::cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }

        const std::size_t posCle = texte.find(cleRecherchee);
        if (posCle == std::string::npos) {
            std::cout << i << " ECHEC CLE\n";
            continue;
        }

        const std::size_t posDeuxPoints = texte.find(':', posCle + cleRecherchee.size());
        if (posDeuxPoints == std::string::npos) {
            std::cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }

        const std::size_t posG1 = texte.find('"', posDeuxPoints + 1);
        if (posG1 == std::string::npos) {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        const std::size_t posG2 = texte.find('"', posG1 + 1);
        if (posG2 == std::string::npos) {
            std::cout << i << " ECHEC GUILLEMET\n";
            continue;
        }

        const std::string brut = texte.substr(posG1 + 1, posG2 - (posG1 + 1));
        std::string valeur;
        for (std::size_t idx = 0; idx < brut.size(); ++idx) {
            if (brut[idx] == '\\' && idx + 1 < brut.size() && brut[idx + 1] == '\\') {
                continue;
            }
            valeur += brut[idx];
        }

        if (valeur.empty()) {
            std::cout << i << " ECHEC VIDE\n";
            continue;
        }

        std::cout << i << " VALEUR " << valeur << '\n';

        if (estCheminAbsolu(valeur)) {
            std::cout << i << " ABSOLU\n";
            std::cout << i << " CHARGE " << valeur << '\n';
        } else {
            std::cout << i << " RELATIF\n";
            const std::size_t posSep = manifeste.find_last_of("\\/");
            const std::string dossier = manifeste.substr(0, posSep + 1);
            std::cout << i << " CHARGE " << dossier << valeur << '\n';
        }
    }

    return 0;
}
