#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::int64_t acceptees = 0;
    std::int64_t emplacements = 0;
    std::int64_t occupes = 0;
    std::int64_t gauche = 0;
    std::int64_t droit = 0;
    std::int64_t sansNom = 0;

    for (std::int64_t i = 0; i < n; ++i) {
        std::int64_t largeur = 0;
        std::int64_t hauteur = 0;
        std::int64_t images = 0;
        std::int64_t oeil = 0;
        std::string nom;
        std::cin >> largeur >> hauteur >> images >> oeil >> nom;

        const bool estSansNom = (nom == "-");
        const std::string nomAffiche = estSansNom ? "SANS-NOM" : nom;

        if (largeur <= 0 || hauteur <= 0) {
            std::cout << "REFUSEE " << nomAffiche << " TAILLE\n";
        } else if (images <= 0 || images > 4) {
            std::cout << "REFUSEE " << nomAffiche << " IMAGES\n";
        } else {
            const std::string nomOeil = (oeil == 0) ? "GAUCHE" : "DROIT";
            std::cout << "CHAINE " << nomAffiche
                      << ' ' << largeur
                      << ' ' << hauteur
                      << ' ' << images
                      << ' ' << nomOeil << '\n';

            ++acceptees;
            emplacements += 4;
            occupes += images;
            if (oeil == 0) {
                ++gauche;
            } else {
                ++droit;
            }
            if (estSansNom) {
                ++sansNom;
            }
        }
    }

    std::cout << "ACCEPTEES " << acceptees << '\n';
    std::cout << "EMPLACEMENTS " << emplacements << '\n';
    std::cout << "OCCUPES " << occupes << '\n';
    std::cout << "GAUCHE " << gauche << '\n';
    std::cout << "DROIT " << droit << '\n';
    std::cout << "SANS NOM " << sansNom << '\n';

    return 0;
}
