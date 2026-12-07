// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"
#include <iostream>
#include "lettres.hpp"

namespace {

// Tables fournies (inutile de les retaper).
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

// Suggestion de decoupage (a vous de decider) :
//   std::string sousCent(int n, bool final);    // 1..99
//   std::string sousMille(int n, bool final);   // 1..999
// 'final' vaut true si le groupe est le DERNIER mot du nombre : « quatre-vingts » et « deux cents »
// prennent un 's' seulement a la fin, et jamais devant « mille ».

std::string sousCent(int n, bool final)
{
    if (n < 20)
        return UNITES[n];

    if (n < 70) {
        int d = n / 10;
        int r = n % 10;

        if (r == 0)
            return DIZAINES[d];

        if (r == 1)
            return std::string(DIZAINES[d]) + " et un";

        return std::string(DIZAINES[d]) + "-" + UNITES[r];
    }

    // 70 a 79
    if (n < 80) {
        if (n == 71)
            return "soixante et onze";

        return "soixante-" + sousCent(n - 60, false);
    }

    // 80 a 99
    if (n == 80)
        return final ? "quatre-vingts" : "quatre-vingt";

    return "quatre-vingt-" + sousCent(n - 80, false);
}

std::string sousCent(int n, bool final)
{
    if (n < 20)
        return UNITES[n];

    if (n < 70) {
        int d = n / 10;
        int r = n % 10;

        if (r == 0)
            return DIZAINES[d];

        if (r == 1)
            return std::string(DIZAINES[d]) + " et un";

        return std::string(DIZAINES[d]) + "-" + UNITES[r];
    }

    // 70 a 79
    if (n < 80) {
        if (n == 71)
            return "soixante et onze";

        return "soixante-" + sousCent(n - 60, false);
    }

    // 80 a 99
    if (n == 80)
        return final ? "quatre-vingts" : "quatre-vingt";

    return "quatre-vingt-" + sousCent(n - 80, false);
}


// 1 a 999
std::string sousMille(int n, bool final)
{
    if (n < 100)
        return sousCent(n, final);

    int centaines = n / 100;
    int reste = n % 100;

    std::string resultat;

    if (centaines == 1) {
        resultat = "cent";
    } else {
        resultat = std::string(UNITES[centaines]) + " cent";
    }

    // condition du s sur cents
    if (reste == 0 && centaines > 1 && final)
        resultat += "s";

    if (reste > 0)
        resultat += " " + sousCent(reste, final);

    return resultat;
}
}  // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0)
        return "";

    if (n == 0)
        return "zero";

    if (n < 1000)
        return sousMille(static_cast<int>(n), true);

    std::string resultat;

    // millions
    if (n >= 1000000) {
        int millions = static_cast<int>(n / 1000000);

        resultat = sousMille(millions, true);

        if (millions == 1)
            resultat += " million";
        else
            resultat += " millions";

        n %= 1000000;
    }

    // milliers
    if (n >= 1000) {
        int milliers = static_cast<int>(n / 1000);

        if (!resultat.empty())
            resultat += " ";

        if (milliers == 1)
            resultat += "mille";
        else {
            resultat += sousMille(milliers, false) + " mille";
        }
        n %= 1000;
    }

    if (n > 0) {
        if (!resultat.empty())
            resultat += " ";

        resultat += sousMille(static_cast<int>(n), true);
    }

    return resultat;
}


std::string montantEnLettres(Montant n)
{
    std::int64_t valeur = static_cast<std::int64_t>(n);

    if (valeur < 0)
        return "";

    std::string resultat = enLettres(valeur);

    // Bonus
    if (valeur >= 1000000 && valeur % 1000000 == 0)
        return resultat + " de francs CFA";

    if (valeur == 0 || valeur == 1)
        return resultat + " franc CFA";

    return resultat + " francs CFA";
}

int main()
{
    std::cout << enLettres(21) << endl;
    std::cout << enLettres(71) << endl;
    std::cout << enLettres(80) << endl;
    std::cout << enLettres(200) << endl;
    std::cout << enLettres(180) << endl;
    std::cout << enLettres(200000) << endl;

    std::cout << montantEnLettres(894017) << endl;
    std::cout << montantEnLettres(1988000) << endl;
    std::cout << montantEnLettres(2000000) << endl;
    
}