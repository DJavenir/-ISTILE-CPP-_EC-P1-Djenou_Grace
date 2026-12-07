// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <limits>   // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{
    // TODO : controler dans l'ordre indique, detecter le depassement AVANT de multiplier
    //        (a * b tient dans un int64_t  <=>  a <= MAX / b, pour a, b > 0), puis calculer.

    if (quantite <= 0){
        erreur = "quantite invalide";
        return false;
    }
    else if (personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    else if (prixUnitaire <= 0 ) {
        erreur = "prix unitaire invalide";
        return false;
    }
    else {
        std::int64_t limit = std::numeric_limits<std::int64_t>::max();

        if ((quantite * personnes * prixUnitaire) > limit ) {
            erreur = "depassement de capacite";
            return false;
        }
    }
    
    resultat = quantite * personnes * prixUnitaire;
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    // TODO : base x taux / 10000, arrondi half-up, en entiers (aucun double !).
    

    if ( 0 < base || base > 10^12 ||  tauxCentiemes < 0 || tauxCentiemes > 10000) {
        return 0;
    }
    
    return ((base * tauxCentiemes) + 5000) /10000;
    
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    
    return appliquerTaux(htBrut, remiseCentiemes);
}

Montant montantTVA(Montant htNet, bool exonere)
{
    const TAUX_TVA_CENTIEMES = 19,25;
    if (exonere != true) {
        double taxe = 0;
    }
    else{
        taxe = htNet * TAUX_TVA_CENTIEMES;
    }
    return htNet + taxe;
}

int main() {

    //montantLigne

    std:: cout << montantLigne(5, 50, 350000) << endl;

    //appliquerTaux
    std:: cout << appliquerTaux(749700, 1925) << endl;
    std:: cout << appliquerTaux(1, 5000) << endl;
    std:: cout << appliquerTaux(1, 4999) << endl;

    //Montant remise
    std:: cout << montantRemise(749700, 2000) << endl;

    //montant TVA
    std:: cout << montantTVA(749700, true) << endl;
    std:: cout << montantTVA(749700, false) << endl;
}
