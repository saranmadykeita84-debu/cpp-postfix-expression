#include "Postfix.h"

//====================================================================================
 // Nom du Programme             : Expression InFixe--> PostFixe                      //                                                //
 // Auteurs                      : Saran Mady Keita et Kadiatou Lamarana Bah          //
 // Date de création             : 6 Novembre 2024                                    //
 // Date de modification         : 14 Novembre 2024                                   //
 // But de programme             : ce programme a pour but de gérer une expression    //
 //                                à partir de son expression infixe reçue sous forme //
 //                                de vecteur et de l'évaluer.                        //
 //                                                                                   //
 //===================================================================================//


Postfix::Postfix(vector<char> tableau) : Tableau(tableau) {}

Postfix::~Postfix() {}

bool Postfix::Valider(vector<char> tableau)
{
    bool expression_valide = true;
    string caracteres_autorises = "0123456789()+-*/%^";

    for (char c : Tableau) 
    {
        if (caracteres_autorises.find(c) == string::npos) 
        {
            expression_valide = false; // Si le caractère n’est pas autorisé, l’expression n’est pas valide
            break;
        }
    }

    if (!expression_valide) 
    {
        cout << "L'expression contient des caractères non autorisés." << endl;
    }
    return expression_valide;
}

bool Postfix::parentheses()
{
    int compteur_parentheses = 0;

    for (char c : Tableau)
    {
        if (c == '(') 
        {
            compteur_parentheses++;
        }
        else if (c == ')') 
        {
            compteur_parentheses--;
        }
    }

    if (compteur_parentheses != 0) 
    {
        cout << "L'expression contient un nombre invalide de parenthèses." << endl;
        return false;
    }
    return true;
}

void Postfix::transformerennombres()
{
    size_t n  = Tableau.size();
    int i = 0;
    while (i < n) 
    {
        if (isdigit(Tableau[i])) 
        { // Si c'est un chiffre
            double nombre = 0;
            bool isDecimal = false;
            double decimalPlace = 0.1;

            // Traitement des chiffres avant la décimale
            while (i < n && isdigit(Tableau[i])) 
            {
                nombre = nombre * 10 + (Tableau[i] - '0');
                i++;
            }

            // Traitement de la partie décimale si présente
            if (i < n && Tableau[i] == '.') 
            {
                isDecimal = true;
                i++;
                while (i < n && isdigit(Tableau[i]))
                {
                    nombre += (Tableau[i] - '0') * decimalPlace;
                    decimalPlace *= 0.1;
                    i++;
                }
            }

            // Ajouter le nombre dans la pile
            Pile.push(nombre);
        }
        else 
        {
            i++;
        }
    }
}

void Postfix::transformerenpostfixe()
{
    stack<char> operatorStack;
    vector<char> postfixExpression;

    for (size_t i = 0; i < Tableau.size(); ++i) 
    {
        if (isdigit(Tableau[i])) 
        { // Si c'est un chiffre
            while (i < Tableau.size() && (isdigit(Tableau[i]) || Tableau[i] == '.'))
            {
                postfixExpression.push_back(Tableau[i]);
                ++i;
            }
            postfixExpression.push_back(' '); // Ajoute un espace pour séparer les nombres
            --i;
        }
        else if (Tableau[i] == '(') { // Si c'est une parenthèse ouvrante
            operatorStack.push(Tableau[i]);
        }
        else if (Tableau[i] == ')')
        { // Si c'est une parenthèse fermante
            while (!operatorStack.empty() && operatorStack.top() != '(')
            {
                postfixExpression.push_back(operatorStack.top());
                postfixExpression.push_back(' ');
                operatorStack.pop();
            }
            if (!operatorStack.empty()) 
            {
                operatorStack.pop(); // Retirer '('
            }
        }
        else if (isOperator(Tableau[i]))
        { // Si c'est un opérateur
            while (!operatorStack.empty() && precedence(operatorStack.top()) >= precedence(Tableau[i]))
            {
                postfixExpression.push_back(operatorStack.top());
                postfixExpression.push_back(' ');
                operatorStack.pop();
            }
            operatorStack.push(Tableau[i]);
        }
    }

    while (!operatorStack.empty())
    { // Pousse les opérateurs restants
        postfixExpression.push_back(operatorStack.top());
        postfixExpression.push_back(' ');
        operatorStack.pop();
    }

    // Nettoyer l'expression postfixée
    Tableau = postfixExpression;
}

int Postfix::precedence(char op)
{
    if (op == '+' || op == '-') return 1;
    else if (op == '*' || op == '/' || op == '%' || op == '^') return 2;
    else if (op == '(') return 0;  // La parenthèse a la priorité la plus faible
    return -1;
}

double Postfix::evaluer_expression() 
{
    stack<double> s;

    for (size_t i = 0; i < Tableau.size(); ++i)
    {
        if (Tableau[i] == ' ') continue;

        if (isdigit(Tableau[i]) || (Tableau[i] == '.')) 
        {
            double operand = 0;
            bool isDecimal = false;
            double decimalPlace = 0.1;

            while (i < Tableau.size() && (isdigit(Tableau[i]) || Tableau[i] == '.')) 
            {
                if (Tableau[i] == '.') 
                {
                    isDecimal = true;
                    i++;
                    continue;
                }

                if (isDecimal) 
                {
                    operand += (Tableau[i] - '0') * decimalPlace;
                    decimalPlace *= 0.1;
                }
                else 
                {
                    operand = operand * 10 + (Tableau[i] - '0');
                }
                ++i;
            }
            --i; // Ajuste pour l'incrément de la boucle
            s.push(operand);
        }
        else if (isOperator(Tableau[i])) 
        {
            double operand2 = s.top();
            s.pop();
            double operand1 = s.top();
            s.pop();

            double result = 0;
            switch (Tableau[i])
            {
            case '+': 
                result = operand1 + operand2;
                break;
            case '-':
                result = operand1 - operand2; 
                break;
            case '*':
                result = operand1 * operand2; 
                break;
            case '/':
                result = operand1 / operand2;
                break;
            case '^': 
                result = pow(operand1, operand2);
                break;
            case '%': 
                result = fmod(operand1, operand2);
                break;
            }

            s.push(result);
        }
    }

    return s.top();
}

vector<char> Postfix::getTableau() 
{
    return Tableau;
}

bool Postfix::isOperator(char c) 
{
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^');
}
