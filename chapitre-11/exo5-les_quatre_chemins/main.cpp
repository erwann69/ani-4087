#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t k = 0;
    if (!(std::cin >> k) || k <= 0) {
        std::cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (std::int64_t i = 1; i <= k; ++i) {
        std::string d;
        std::string v;
        std::string l;
        std::string r;
        std::string b;
        std::string g;
        std::cin >> d >> v >> l >> r >> b >> g;

        std::int64_t chargees = 0;
        std::int64_t liberees = 0;
        bool libChargee = false;
        std::string etatLib;
        std::string source;
        bool pointEntree = false;
        bool casqueOk = false;

        if (d == "SIMULATEUR") {
            std::cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        } else {
            if (v != "-") {
                if (v == "ABSENT") {
                    std::cout << i << " VARIABLE IGNOREE\n";
                } else {
                    libChargee = true;
                    ++chargees;
                    etatLib = v;
                    source = "VARIABLE";
                    std::cout << i << " VARIABLE CHARGEE\n";
                }
            }

            if (!libChargee) {
                if (l == "ABSENT") {
                    std::cout << i << " LOADER ABSENT\n";
                } else {
                    libChargee = true;
                    ++chargees;
                    etatLib = l;
                    source = "LOADER";
                    std::cout << i << " LOADER CHARGE\n";
                }
            }

            if (libChargee) {
                if (etatLib == "BON") {
                    pointEntree = true;
                } else {
                    libChargee = false;
                    ++liberees;
                    std::cout << i << " SANS_ENTREE\n";
                }
            }

            if (!pointEntree) {
                std::cout << i << " DIRECT " << r << '\n';
                if (r == "NEGO_KO" || r == "BON") {
                    libChargee = true;
                    ++chargees;
                    source = "DIRECT";
                    if (r == "BON") {
                        pointEntree = true;
                    }
                }
            }

            if (!pointEntree) {
                std::cout << i << " BACKEND INDISPONIBLE\n";
                if (libChargee) {
                    libChargee = false;
                    ++liberees;
                }
            } else {
                std::cout << i << " BACKEND OPENXR " << source << '\n';
                if (b == "NON") {
                    libChargee = false;
                    ++liberees;
                    std::cout << i << " LIAISON ECHOUEE\n";
                } else {
                    casqueOk = true;
                }
            }
        }

        if (casqueOk) {
            std::cout << i << " NIVEAU 1 CASQUE\n";
        } else if (g == "OUI") {
            std::cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        } else {
            std::cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";
        }

        std::cout << i << " CHARGEES " << chargees
                  << " LIBEREES " << liberees << '\n';
    }

    return 0;
}
