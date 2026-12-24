#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Hote {
    std::string ip;
    std::string code;
    long long derniere;
};

}  // namespace

int main() {
    long long delai = 0;
    long long n = 0;
    if (!(std::cin >> delai >> n)) {
        return 0;
    }

    std::vector<Hote> hotes;
    long long arrivees = 0;
    long long partis = 0;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string type;
        if (!(std::cin >> t >> type)) {
            return 0;
        }

        std::vector<Hote> restants;
        for (const Hote& h : hotes) {
            if (t - h.derniere > delai) {
                std::printf("%lld PARTI %s %s\n", t, h.ip.c_str(), h.code.c_str());
                ++partis;
            } else {
                restants.push_back(h);
            }
        }
        hotes = restants;

        if (type == "BALISE") {
            std::string ip;
            std::string code;
            if (!(std::cin >> ip >> code)) {
                return 0;
            }

            bool trouve = false;
            for (Hote& h : hotes) {
                if (h.ip == ip && h.code == code) {
                    h.derniere = t;
                    trouve = true;
                    break;
                }
            }
            if (!trouve) {
                hotes.push_back({ip, code, t});
                ++arrivees;
            }
        } else if (type == "LISTE") {
            if (hotes.empty()) {
                std::printf("%lld VIDE\n", t);
            } else {
                for (const Hote& h : hotes) {
                    const long long age = t - h.derniere;
                    std::printf("%lld HOTE %s %s %lld\n",
                                t, h.ip.c_str(), h.code.c_str(), age);
                }
            }
        }
    }

    std::printf("ARRIVEES %lld PARTIS %lld\n", arrivees, partis);
    return 0;
}
