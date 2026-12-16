#include <array>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::uint64_t n = 0;
    std::uint64_t v = 0;
    std::int64_t nbOrdres = 0;
    if (!(std::cin >> n >> v >> nbOrdres)) {
        return 0;
    }

    if (n == 0) {
        n = 1;
    }
    if (nbOrdres < 0) {
        nbOrdres = 0;
    }

    std::array<std::uint64_t, 26> variables{};
    variables.fill(v);

    std::uint64_t prochaine = 0;
    bool empruntee = false;

    for (std::int64_t i = 0; i < nbOrdres; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "acquire") {
            std::string nomVar;
            std::cin >> nomVar;
            const std::size_t idx = static_cast<std::size_t>(nomVar[0] - 'a');

            if (empruntee) {
                std::cout << "ACQUIRE FAUX " << nomVar[0] << ' ' << variables[idx] << '\n';
            } else {
                variables[idx] = prochaine;
                empruntee = true;
                std::cout << "ACQUIRE VRAI " << nomVar[0] << ' ' << variables[idx] << '\n';
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE FAUX\n";
            } else {
                prochaine = (prochaine + 1ULL) % n;
                empruntee = false;
                std::cout << "RELEASE VRAI\n";
            }
        } else if (ordre == "last") {
            const std::uint64_t j = (prochaine + n - 1ULL) % n;
            std::cout << "LAST " << j << '\n';
        }
    }

    std::cout << "EMPRUNTEE " << (empruntee ? "OUI" : "NON") << '\n';
    std::cout << "PROCHAINE " << prochaine << '\n';

    return 0;
}
