#ifndef POSTFIX_H
#define POSTFIX_H

#include <iostream>
#include <stack>
#include <vector>
#include <cmath>
#include <string>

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

class Postfix 
{
private:
    stack<double> Pile;       // Pile pour évaluer l'expression
    vector<char> Tableau;     // Expression sous forme de tableau (caractères)

public:
    Postfix(vector<char> tableau);  // Constructeur

    ~Postfix();  // Destructeur

    bool Valider(vector<char> tableau);                 // Validation de l'expression
    bool parentheses();             // Vérification des parenthèses
    void transformerennombres();   // Transformation en nombres
    void transformerenpostfixe();  // Conversion infixe en postfixe
    int precedence(char op);       // Détermine la priorité d'un opérateur
    double evaluer_expression();  // Évalue l'expression postfixée
    vector<char> getTableau();    // Retourne l'expression postfixée

    bool isOperator(char c);      // Vérifie si un caractère est un opérateur
};

#endif  // POSTFIX_H
