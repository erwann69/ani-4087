#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool LireEntierPositif(const std::string& s, long long& out) {
    if (s.empty()) {
        return false;
    }
    char* end = nullptr;
    const long long val = std::strtoll(s.c_str(), &end, 10);
    if (end == s.c_str() || *end != '\0' || val <= 0) {
        return false;
    }
    out = val;
    return true;
}

bool LireDouble(const std::string& s, double& out) {
    if (s.empty()) {
        return false;
    }
    char* end = nullptr;
    const double val = std::strtod(s.c_str(), &end);
    if (end == s.c_str() || *end != '\0' || !std::isfinite(val)) {
        return false;
    }
    out = val;
    return true;
}

std::vector<std::string> DecouperMots(const std::string& ligne) {
    std::vector<std::string> mots;
    std::istringstream iss(ligne);
    std::string mot;
    while (iss >> mot) {
        mots.push_back(mot);
    }
    return mots;
}

bool EstFormeValide(const std::string& forme) {
    return forme == "cube" || forme == "plan" || forme == "sphere";
}

}  // namespace

int main() {
    std::string entete;
    if (!std::getline(std::cin, entete)) {
        std::printf("REFUS ENTETE\n");
        std::printf("LIEU_PRECEDENT_GARDE\n");
        return 0;
    }

    const std::vector<std::string> mots_entete = DecouperMots(entete);
    long long prochain = 0;
    if (mots_entete.size() != 4 || mots_entete[0] != "lieu" ||
        !LireEntierPositif(mots_entete[3], prochain)) {
        std::printf("REFUS ENTETE\n");
        std::printf("LIEU_PRECEDENT_GARDE\n");
        return 0;
    }

    if (mots_entete[2] != "1") {
        std::printf("REFUS VERSION\n");
        std::printf("LIEU_PRECEDENT_GARDE\n");
        return 0;
    }

    std::set<long long> ids_charges;
    long long max_id = 0;
    long long charges = 0;
    long long ignores = 0;
    long long corriges = 0;

    std::string ligne;
    long long num_ligne = 1;
    while (std::getline(std::cin, ligne)) {
        ++num_ligne;
        const std::vector<std::string> mots = DecouperMots(ligne);

        long long id = 0;
        double vals[10] = {0.0};
        bool ok_parse = (mots.size() == 13 && mots[0] == "element" &&
                         LireEntierPositif(mots[1], id));
        if (ok_parse) {
            for (int i = 0; i < 10; ++i) {
                if (!LireDouble(mots[static_cast<std::size_t>(3 + i)], vals[i])) {
                    ok_parse = false;
                    break;
                }
            }
        }

        if (!ok_parse) {
            std::printf("%lld IGNOREE TRONQUEE\n", num_ligne);
            ++ignores;
            continue;
        }

        if (!EstFormeValide(mots[2])) {
            std::printf("%lld IGNOREE FORME\n", num_ligne);
            ++ignores;
            continue;
        }

        if (ids_charges.find(id) != ids_charges.end()) {
            std::printf("%lld IGNOREE DOUBLON\n", num_ligne);
            ++ignores;
            continue;
        }

        const double sx = vals[7];
        const double sy = vals[8];
        const double sz = vals[9];
        if (sx <= 0.0 || sy <= 0.0 || sz <= 0.0) {
            std::printf("%lld IGNOREE TAILLE\n", num_ligne);
            ++ignores;
            continue;
        }

        double qx = vals[3];
        double qy = vals[4];
        double qz = vals[5];
        double qw = vals[6];
        const double len = std::sqrt(qx * qx + qy * qy + qz * qz + qw * qw);
        if (len < 0.000001) {
            std::printf("%lld IGNOREE ORIENTATION\n", num_ligne);
            ++ignores;
            continue;
        }

        ids_charges.insert(id);
        if (id > max_id) {
            max_id = id;
        }
        ++charges;

        if (std::fabs(len - 1.0) > 0.001) {
            qx /= len;
            qy /= len;
            qz /= len;
            qw /= len;
            ++corriges;
            std::printf("%lld CORRIGEE %.4f %.4f %.4f %.4f\n",
                        num_ligne, qx, qy, qz, qw);
        } else {
            std::printf("%lld OK\n", num_ligne);
        }
    }

    const long long prochain_final = (max_id + 1 > prochain) ? (max_id + 1) : prochain;
    std::printf("CHARGES %lld IGNORES %lld CORRIGES %lld\n", charges, ignores, corriges);
    std::printf("PROCHAIN %lld\n", prochain_final);
    return 0;
}
