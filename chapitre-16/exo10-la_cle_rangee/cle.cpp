#include <cctype>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>

namespace {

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

std::string ExtraireDossier(const std::string& chemin_norm) {
    const std::size_t pos = chemin_norm.rfind('/');
    if (pos == std::string::npos) {
        return "";
    }
    return chemin_norm.substr(0, pos);
}

}  // namespace

int main() {
    std::string machine_travail;
    std::string depot;
    long long k = 0;
    if (!(std::cin >> machine_travail >> depot >> k)) {
        return 0;
    }

    const std::string depot_norm = NormaliserChemin(depot);
    const std::string prefixe_depot = depot_norm + "/";

    std::set<std::pair<std::string, std::string>> endroits;
    bool a_copie_ailleurs = false;
    bool a_dans_depot = false;

    for (long long i = 1; i <= k; ++i) {
        std::string machine;
        std::string chemin;
        if (!(std::cin >> machine >> chemin)) {
            return 0;
        }

        const std::string chemin_norm = NormaliserChemin(chemin);
        const std::string dossier = ExtraireDossier(chemin_norm);
        endroits.insert({machine, dossier});

        const bool est_ici = (machine == machine_travail);
        if (!est_ici) {
            a_copie_ailleurs = true;
        }

        const bool dans_depot =
            est_ici &&
            (chemin_norm.compare(0, prefixe_depot.size(), prefixe_depot) == 0);
        if (dans_depot) {
            a_dans_depot = true;
        }

        std::printf("%lld %s %s\n",
                    i,
                    est_ici ? "ICI" : "AILLEURS",
                    dans_depot ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT");
    }

    std::string mdp_machine;
    std::string mdp_chemin;
    bool mdp_a_cote = false;
    if (std::cin >> mdp_machine >> mdp_chemin) {
        const std::string mdp_norm = NormaliserChemin(mdp_chemin);
        const std::string mdp_dossier = ExtraireDossier(mdp_norm);
        mdp_a_cote = (endroits.find({mdp_machine, mdp_dossier}) != endroits.end());
    }

    const std::size_t nb_endroits = endroits.size();
    std::printf("ENDROITS %zu\n", nb_endroits);

    const bool manque_endroits = (nb_endroits < 3);
    if (manque_endroits) {
        std::printf("MANQUE_ENDROITS\n");
    }
    if (!a_copie_ailleurs) {
        std::printf("AUCUNE_COPIE_AILLEURS\n");
    }
    if (mdp_a_cote) {
        std::printf("MOT_DE_PASSE_A_COTE\n");
    }

    const bool valide =
        !manque_endroits && a_copie_ailleurs && !mdp_a_cote && !a_dans_depot;
    std::printf("%s\n", valide ? "FICHE_VALIDE" : "FICHE_A_REPRENDRE");
    return 0;
}
