#include <iostream>
#include <stack>
#include <vector>
#include <cmath>
#include <string>
#include "Postfix.h"

using namespace std;

//====================================================================================
 // Nom du Programme             : Expression InFixe--> PostFixe                      //                                                //
 // Auteurs                      : Saran Mady Keita et Kadiatou Lamarana Bah          //
 // Date de création             : 6 Novembre 2024                                    //
 // Date de modification         : 14 Novembre 2024                                   //
 // But de programme             : ce programme a pour but de gérer une expression    //
 //                                à partir de son expression infixe recue sous forme //
 //                                de vecteur et de l'évaluer.                        //
 //                                                                                   //
 //===================================================================================//

void afficherIntroduction() 
{
    cout << "********************************************* " << endl;
    cout << " Ce projet est realiser par : " << endl;
    cout << "********************************************* " << endl;
    cout << " Nom et Prenom : Keita Saran Mady " << endl;
    cout << " Code Permanent : KEIS02060000 " << endl;
    cout << "********************************************* " << endl;
    cout << " Nom et Prenom : Bah Kadiatou Lamarana " << endl;
    cout << " Code Permanent : BAHK30629900 " << endl;
    cout << "********************************************* " << endl;
}

bool demanderRepetition()
{
    cout << "Voulez-vous avancer pour tester à nouveau le programme ? (oui/non) : ";
    string autorisation;
    getline(cin, autorisation);
    return (autorisation == "oui");
}

int main() 
{
    afficherIntroduction();
    vector<char> tableau;
    bool avancer = true;
    while (avancer)
    { // Boucle pour permettre à l'utilisateur de tester plusieurs expressions
        string infixExpression;
        cout << "Entrez une expression infixe : ";
        getline(cin, infixExpression);  // Lecture de l'expression infixe

        vector<char> tableau(infixExpression.begin(), infixExpression.end());
        Postfix postfix(tableau);

        if (postfix.Valider(tableau) && postfix.parentheses())
        {
            postfix.transformerenpostfixe();
            vector<char> postfixExpression = postfix.getTableau();
            cout << "Expression postfixee : ";
            for (char c : postfixExpression) 
            {
                cout << c;
            }

            cout << endl;

            cout << "Resultat : " << postfix.evaluer_expression() << endl;
        }

        avancer = demanderRepetition();
    }

    return 0;
}
