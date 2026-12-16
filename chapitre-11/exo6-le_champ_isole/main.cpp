
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string lireLignePropre() {
    std::string ligne;
    if (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
    }
    return ligne;
}

bool estIdentifiantChar(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           (c == '_');
}

bool estCommentaire(const std::string& texte) {
    std::size_t pos = 0;
    while (pos < texte.size() && (texte[pos] == ' ' || texte[pos] == '\t')) {
        ++pos;
    }
    return (pos + 1 < texte.size()) &&
           (texte[pos] == '/') &&
           (texte[pos + 1] == '/');
}

bool contientNomEntier(const std::string& texte, const std::string& nom) {
    if (nom.empty() || texte.size() < nom.size()) {
        return false;
    }
    std::size_t pos = texte.find(nom, 0);
    while (pos != std::string::npos) {
        const bool avantOk = (pos == 0) || !estIdentifiantChar(texte[pos - 1]);
        const std::size_t fin = pos + nom.size();
        const bool apresOk = (fin == texte.size()) || !estIdentifiantChar(texte[fin]);
        if (avantOk && apresOk) {
            return true;
        }
        pos = texte.find(nom, pos + 1);
    }
    return false;
}

bool contientUnDesNoms(const std::string& texte, const std::vector<std::string>& noms) {
    for (const std::string& nom : noms) {
        if (contientNomEntier(texte, nom)) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> lireListeEnTete() {
    std::vector<std::string> noms;
    const std::string ligne = lireLignePropre();
    std::istringstream iss(ligne);
    std::string etiquette;
    std::int64_t compte = 0;
    if (!(iss >> etiquette >> compte) || compte <= 0) {
        return noms;
    }
    for (std::int64_t i = 0; i < compte; ++i) {
        std::string nom;
        if (iss >> nom) {
            noms.push_back(nom);
        }
    }
    return noms;
}

int main() {
    const std::vector<std::string> nomsChoix = lireListeEnTete();
    const std::vector<std::string> nomsDefinis = lireListeEnTete();

    const std::string ligneN = lireLignePropre();
    const std::int64_t n = ligneN.empty() ? 0 : std::stoll(ligneN);

    std::int64_t decisions = 0;
    std::int64_t fuites = 0;
    std::int64_t definis = 0;

    for (std::int64_t l = 1; l <= n; ++l) {
        const std::string ligne = lireLignePropre();
        const std::size_t posEspace = ligne.find(' ');

        std::string zone;
        std::string texte;
        if (posEspace == std::string::npos) {
            zone = ligne;
        } else {
            zone = ligne.substr(0, posEspace);
            texte = ligne.substr(posEspace + 1);
        }

        if (estCommentaire(texte)) {
            continue;
        }

        const bool aChoix = contientUnDesNoms(texte, nomsChoix);
        const bool aDefini = contientUnDesNoms(texte, nomsDefinis);

        if (aChoix) {
            if (zone == "INIT") {
                ++decisions;
            } else if (zone == "BOUCLE" || zone == "SCENE") {
                ++fuites;
                std::cout << "FUITE " << l << ' ' << zone << '\n';
            }
        }

        if (aDefini && zone != "FABRIQUE") {
            ++definis;
            std::cout << "DEFINI " << l << ' ' << zone << '\n';
        }
    }

    std::cout << "DECISIONS " << decisions << '\n';
    std::cout << "FUITES " << fuites << '\n';
    std::cout << "DEFINIS " << definis << '\n';

    if (fuites == 0 && definis == 0) {
        std::cout << "ABSTRACTION TENUE\n";
    } else {
        std::cout << "ABSTRACTION FUIT\n";
    }

    return 0;
}
