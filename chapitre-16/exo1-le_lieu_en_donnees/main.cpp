#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

struct Garde {
    std::string nom;
    long long id_stable;
    long long id_reutilise;
};

long long PlusPetitLibre(const std::map<long long, std::string>& lieu) {
    long long id = 1;
    for (const auto& entry : lieu) {
        if (entry.first == id) {
            ++id;
        } else if (entry.first > id) {
            break;
        }
    }
    return id;
}

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::map<long long, std::string> stable;
    std::map<long long, std::string> reutilise;
    std::map<std::string, long long> id_par_nom_stable;
    std::map<std::string, long long> id_par_nom_reutilise;
    std::vector<Garde> gardes;

    long long prochain = 1;
    long long erreurs = 0;

    for (long long i = 0; i < n; ++i) {
        std::string op;
        if (!(std::cin >> op)) {
            return 0;
        }

        if (op == "AJOUT") {
            std::string nom;
            if (!(std::cin >> nom)) {
                return 0;
            }
            const long long id_s = prochain++;
            const long long id_r = PlusPetitLibre(reutilise);
            stable[id_s] = nom;
            reutilise[id_r] = nom;
            id_par_nom_stable[nom] = id_s;
            id_par_nom_reutilise[nom] = id_r;
        } else if (op == "SUPPR") {
            std::string nom;
            if (!(std::cin >> nom)) {
                return 0;
            }
            const long long id_s = id_par_nom_stable[nom];
            const long long id_r = id_par_nom_reutilise[nom];
            stable.erase(id_s);
            reutilise.erase(id_r);
            id_par_nom_stable.erase(nom);
            id_par_nom_reutilise.erase(nom);
        } else if (op == "GARDE") {
            std::string nom;
            if (!(std::cin >> nom)) {
                return 0;
            }
            gardes.push_back({nom, id_par_nom_stable[nom], id_par_nom_reutilise[nom]});
        } else if (op == "RETROUVE") {
            long long g = 0;
            if (!(std::cin >> g)) {
                return 0;
            }
            const Garde& garde = gardes[static_cast<std::size_t>(g - 1)];

            const auto it_s = stable.find(garde.id_stable);
            const std::string res_s = (it_s != stable.end()) ? it_s->second : "ABSENT";

            const auto it_r = reutilise.find(garde.id_reutilise);
            const std::string res_r = (it_r != reutilise.end()) ? it_r->second : "ABSENT";

            if (it_r != reutilise.end() && it_r->second != garde.nom) {
                ++erreurs;
            }

            std::printf("%lld STABLE %s REUTILISE %s\n",
                        g, res_s.c_str(), res_r.c_str());
        }
    }

    if (stable.empty()) {
        std::printf("AUCUN\n");
    } else {
        for (const auto& entry : stable) {
            std::printf("%lld %s\n", entry.first, entry.second.c_str());
        }
    }

    std::printf("PROCHAIN %lld\n", prochain);
    std::printf("ERREURS %lld\n", erreurs);
    return 0;
}
