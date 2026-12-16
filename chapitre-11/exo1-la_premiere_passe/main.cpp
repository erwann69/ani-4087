#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <vector>

bool estMotChar(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           (c == '_');
}

bool estSymboleVariable(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           (c == '_');
}

bool commenceParCommentaire(const std::string& ligne) {
    std::size_t pos = 0;
    while (pos < ligne.size() && (ligne[pos] == ' ' || ligne[pos] == '\t')) {
        ++pos;
    }
    return (pos + 1 < ligne.size()) &&
           (ligne[pos] == '/') &&
           (ligne[pos + 1] == '/');
}

void extraireVariables(const std::string& ligne,
                       std::vector<std::string>& ordre,
                       std::set<std::string>& vues) {
    const std::size_t len = ligne.size();
    for (std::size_t i = 0; i + 4 <= len; ++i) {
        if (ligne[i] == 'N' && ligne[i + 1] == 'K' && ligne[i + 2] == '_') {
            if (i > 0 && estMotChar(ligne[i - 1])) {
                continue;
            }
            std::size_t j = i + 3;
            while (j < len && estSymboleVariable(ligne[j])) {
                ++j;
            }
            if (j > i + 3 && j < len && ligne[j] == '=') {
                const std::string nom = ligne.substr(i, j - i);
                if (vues.insert(nom).second) {
                    ordre.push_back(nom);
                }
            }
        }
    }
}

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "ENTETE 0\n";
        std::cout << "IGNOREES 0\n";
        std::cout << "VARIABLE AUCUNE\n";
        std::cout << "PART 0\n";
        return 0;
    }

    std::string restePremiereLigne;
    std::getline(std::cin, restePremiereLigne);

    std::int64_t entete = 0;
    bool dansEntete = true;
    std::vector<std::string> variables;
    std::set<std::string> variablesVues;

    for (std::int64_t idx = 0; idx < n; ++idx) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            break;
        }
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (dansEntete) {
            if (commenceParCommentaire(ligne)) {
                ++entete;
                extraireVariables(ligne, variables, variablesVues);
            } else {
                dansEntete = false;
            }
        }
    }

    const std::int64_t ignorees = n - entete;
    const std::int64_t part = (100 * entete) / n;

    std::cout << "ENTETE " << entete << '\n';
    std::cout << "IGNOREES " << ignorees << '\n';

    if (variables.empty()) {
        std::cout << "VARIABLE AUCUNE\n";
    } else {
        for (const std::string& nom : variables) {
            std::cout << "VARIABLE " << nom << '\n';
        }
    }

    std::cout << "PART " << part << '\n';

    return 0;
}
