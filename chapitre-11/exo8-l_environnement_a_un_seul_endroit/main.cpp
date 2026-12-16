#include <array>
#include <cstdint>
#include <iostream>
#include <sstream>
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

bool lireEntierDebut(const std::string& texte, std::size_t& pos, std::int64_t& resultat) {
    while (pos < texte.size() && (texte[pos] == ' ' || texte[pos] == '\t')) {
        ++pos;
    }

    int signe = 1;
    if (pos < texte.size() && (texte[pos] == '+' || texte[pos] == '-')) {
        if (texte[pos] == '-') {
            signe = -1;
        }
        ++pos;
    }

    std::uint64_t valeurAbs = 0;
    bool aChiffre = false;
    while (pos < texte.size() && texte[pos] >= '0' && texte[pos] <= '9') {
        aChiffre = true;
        valeurAbs = valeurAbs * 10 + static_cast<std::uint64_t>(texte[pos] - '0');
        ++pos;
    }

    if (!aChiffre) {
        resultat = 0;
        return false;
    }

    if (signe < 0) {
        resultat = -static_cast<std::int64_t>(valeurAbs);
    } else {
        resultat = static_cast<std::int64_t>(valeurAbs);
    }
    return true;
}

std::string lireInterrupteur(const std::string& valeur) {
    if (valeur[0] == '0' || valeur == "false") {
        return "NON";
    }
    return "OUI";
}

bool estSeparateurPose(char c) {
    return c == ',' || c == ' ' || c == '\t';
}

bool lirePose(const std::string& valeur, std::array<std::int64_t, 5>& coords) {
    std::size_t pos = 0;
    std::size_t lus = 0;

    while (pos < valeur.size() && lus < 5) {
        std::int64_t nombre = 0;
        if (!lireEntierDebut(valeur, pos, nombre)) {
            break;
        }
        coords[lus] = nombre;
        ++lus;

        while (pos < valeur.size() && estSeparateurPose(valeur[pos])) {
            ++pos;
        }
    }

    return lus == 5;
}

int main() {
    const std::string ligne1 = lireLignePropre();
    if (ligne1.empty()) {
        return 0;
    }

    std::string backend;
    std::int64_t hz = 0;
    std::string demi;
    std::string profondeur;
    std::string liste;
    std::int64_t latence = 0;

    {
        std::istringstream iss(ligne1);
        iss >> backend >> hz >> demi >> profondeur >> liste >> latence;
    }

    std::string loader = lireLignePropre();

    const std::string lignePose = lireLignePropre();
    bool poseFixe = false;
    std::array<std::int64_t, 5> pose = {0, 0, 0, 0, 0};
    {
        std::istringstream iss(lignePose);
        std::string typePose;
        iss >> typePose;
        if (typePose == "FIXE") {
            poseFixe = true;
            for (std::size_t i = 0; i < 5; ++i) {
                iss >> pose[i];
            }
        }
    }

    const std::string ligneM = lireLignePropre();
    const std::int64_t m = ligneM.empty() ? 0 : std::stoll(ligneM);

    std::int64_t appliquees = 0;
    std::int64_t ignorees = 0;

    for (std::int64_t i = 0; i < m; ++i) {
        const std::string ligneVar = lireLignePropre();
        const std::size_t posEgal = ligneVar.find('=');
        if (posEgal == std::string::npos) {
            ++ignorees;
            continue;
        }

        const std::string nom = ligneVar.substr(0, posEgal);
        const std::string valeur = ligneVar.substr(posEgal + 1);

        if (valeur.empty()) {
            ++ignorees;
            continue;
        }

        if (nom == "NK_XR_BACKEND") {
            if (valeur == "openxr") {
                backend = "OPENXR";
                ++appliquees;
            } else {
                ++ignorees;
            }
        } else if (nom == "NK_XR_HZ") {
            std::size_t pos = 0;
            lireEntierDebut(valeur, pos, hz);
            ++appliquees;
        } else if (nom == "NK_XR_SIM_LATENCY_MS") {
            std::size_t pos = 0;
            lireEntierDebut(valeur, pos, latence);
            ++appliquees;
        } else if (nom == "NK_XR_HALF_RATE") {
            demi = lireInterrupteur(valeur);
            ++appliquees;
        } else if (nom == "NK_XR_DEPTH_LAYER") {
            profondeur = lireInterrupteur(valeur);
            ++appliquees;
        } else if (nom == "NK_XR_LIST_EXT") {
            liste = lireInterrupteur(valeur);
            ++appliquees;
        } else if (nom == "NK_XR_OPENXR_LOADER") {
            loader = valeur;
            ++appliquees;
        } else if (nom == "NK_XR_SIM_POSE") {
            std::array<std::int64_t, 5> nouvellePose = {0, 0, 0, 0, 0};
            if (lirePose(valeur, nouvellePose)) {
                poseFixe = true;
                pose = nouvellePose;
                ++appliquees;
            } else {
                ++ignorees;
            }
        } else {
            ++ignorees;
        }
    }

    std::cout << "BACKEND " << backend << '\n';
    std::cout << "HZ " << hz << '\n';
    std::cout << "DEMI " << demi << '\n';
    std::cout << "PROFONDEUR " << profondeur << '\n';
    std::cout << "LISTE " << liste << '\n';
    std::cout << "LOADER " << loader << '\n';
    std::cout << "LATENCE " << latence << '\n';

    if (poseFixe) {
        std::cout << "POSE FIXE"
                  << ' ' << pose[0]
                  << ' ' << pose[1]
                  << ' ' << pose[2]
                  << ' ' << pose[3]
                  << ' ' << pose[4] << '\n';
    } else {
        std::cout << "POSE LIBRE\n";
    }

    std::cout << "APPLIQUEES " << appliquees << '\n';
    std::cout << "IGNOREES " << ignorees << '\n';

    return 0;
}
