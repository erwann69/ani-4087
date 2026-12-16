#include <cstdint>
#include <iostream>
#include <string>

struct ChaineOeil {
    std::int64_t index = 0;
    bool empruntee = false;
};

int main() {
    std::int64_t k = 0;
    std::int64_t n = 0;
    if (!(std::cin >> k >> n)) {
        return 0;
    }

    bool trameOuverte = false;
    ChaineOeil gauche;
    ChaineOeil droite;

    std::int64_t journal = 0;
    std::int64_t avertissements = 0;
    std::int64_t silencieux = 0;

    for (std::int64_t num = 1; num <= n; ++num) {
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "wait") {
            if (trameOuverte) {
                ++journal;
                std::cout << num << " wait REFUSE\n";
            } else {
                std::cout << num << " wait OK\n";
            }
        } else if (cmd == "begin") {
            if (trameOuverte) {
                ++journal;
                std::cout << num << " begin REFUSE\n";
            } else {
                trameOuverte = true;
                std::cout << num << " begin OK\n";
            }
        } else if (cmd == "acquire") {
            std::string oeil;
            std::cin >> oeil;
            ChaineOeil& chaine = (oeil == "G") ? gauche : droite;

            if (chaine.empruntee) {
                ++silencieux;
                std::cout << num << " acquire REFUSE\n";
            } else {
                chaine.empruntee = true;
                std::cout << num << " acquire OK " << chaine.index << '\n';
            }
        } else if (cmd == "release") {
            std::string oeil;
            std::cin >> oeil;
            ChaineOeil& chaine = (oeil == "G") ? gauche : droite;

            if (!chaine.empruntee) {
                ++silencieux;
                std::cout << num << " release REFUSE\n";
            } else {
                chaine.empruntee = false;
                chaine.index = (chaine.index + 1) % k;
                std::cout << num << " release OK\n";
            }
        } else if (cmd == "end") {
            std::string arg1;
            std::cin >> arg1;

            if (arg1 == "-") {
                if (!trameOuverte) {
                    ++journal;
                    std::cout << num << " end REFUSE AUCUNE\n";
                } else {
                    trameOuverte = false;
                    std::cout << num << " end OK\n";
                }
            } else {
                std::int64_t g = std::stoll(arg1);
                std::int64_t d = 0;
                std::cin >> d;

                if (!trameOuverte) {
                    ++journal;
                    std::cout << num << " end REFUSE AUCUNE\n";
                } else if (g == 1 && gauche.empruntee) {
                    trameOuverte = false;
                    ++journal;
                    std::cout << num << " end REFUSE ACQUISE G\n";
                } else if (d == 1 && droite.empruntee) {
                    trameOuverte = false;
                    ++journal;
                    std::cout << num << " end REFUSE ACQUISE D\n";
                } else {
                    trameOuverte = false;
                    std::string sortie = "OK";
                    if (g == 0) {
                        sortie += " AVERT G";
                        ++avertissements;
                    }
                    if (d == 0) {
                        sortie += " AVERT D";
                        ++avertissements;
                    }
                    std::cout << num << " end " << sortie << '\n';
                }
            }
        }
    }

    std::cout << "JOURNAL " << journal << '\n';
    std::cout << "AVERTISSEMENTS " << avertissements << '\n';
    std::cout << "SILENCIEUX " << silencieux << '\n';

    return 0;
}
