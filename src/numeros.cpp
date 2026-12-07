// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"
#include <algorithm>
#include <cctype>

// Vous pouvez ajouter ici des fonctions auxiliaires (de preference dans un namespace anonyme).

std::string genererNumero(const std::string& type, int annee, int sequence)
{
    string a = type;
    int b = annee;
    int c = sequence;

    transform(type.begin(), type.end(), type.begin(), ::toupper);
    if (type == "DEV" || type == "FAC" || type == "AV") {
        return "type di Ørent de DEV, FAC, AV";
    
    }
    
    // TODO : valider, puis construire "TYPE-ANNEE-SSSS" (zeros a gauche jusqu'a 4 chiffres).

    if(annee != 1 || sequence != 1) {
        return " L'année et le sequense dont uniquement des chiffre";
    }
    if (annee < 2000 || annee > 2999){
        return "Hors 2000...2999 : l'année doit ebtre compris entre 2000 et 2999";
    }

    if (sequence > 999999999 ) {
        return "le nombre ne peut pas dépasse 9999999";
    }
    else if (to_string(sequence).size() < 4) {
        string sequence = to_string(sequence);
        while (sequence.size() 4 ) {
            sequence = "0" + sequence;
        }
        return int (sequence);
    }

    return {type, annee, sequence};
}

bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    texte = genererNumero(type,annee, sequence);
    if (texte != 1) {
        erreur = "les morceaux vides";
    }
    return type = texte[0], annee = stactic_cast(int)texte[1], sequence = stactic_cast(int)texte[2];

}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    // TODO : parcourir la liste ; reutiliser analyserNumero ; attendu = 1, 2, 3, ...
    (void)numeros;
    erreur = "A FAIRE";
    return false;
}
