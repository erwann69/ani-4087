#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Message {
    long long arrivee;
    long long id;
    std::string action;
};

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Message> messages(static_cast<std::size_t>(n));
    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        long long id = 0;
        std::string action;
        long long lat = 0;
        if (!(std::cin >> t >> id >> action >> lat)) {
            return 0;
        }
        messages[static_cast<std::size_t>(i)] = {t + lat, id, action};
    }

    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& a, const Message& b) {
                         return a.arrivee < b.arrivee;
                     });

    long long proprio = 0;
    long long accordes = 0;
    long long refuses = 0;
    long long ignores = 0;

    for (const Message& m : messages) {
        const char* resultat = "";
        if (m.action == "PRENDRE") {
            if (proprio == 0) {
                proprio = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else {
            if (proprio == m.id) {
                proprio = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }

        std::printf("%lld %lld %s %s\n",
                    m.arrivee, m.id, m.action.c_str(), resultat);
    }

    std::printf("ACCORDES %lld REFUSES %lld IGNORES %lld\n",
                accordes, refuses, ignores);
    std::printf("PROPRIETAIRE %lld\n", proprio);
    return 0;
}
