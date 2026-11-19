#include <iostream>
#include <string>

using namespace std;

int main()
{
    int k;
    int n;

    cin >> k >> n;

    bool trameOuverte = false;

    int indexG = 0;
    int indexD = 0;

    bool emprunteeG = false;
    bool emprunteeD = false;

    int journal = 0;
    int avertissements = 0;
    int silencieux = 0;

    for (int numero = 1; numero <= n; numero++)
    {
        string commande;

        cin >> commande;

        cout << numero << " " << commande;

        if (commande == "acquire" || commande == "release")
        {
            string oeil;
            cin >> oeil;

            cout << " " << oeil;

            bool& empruntee =
                (oeil == "G") ? emprunteeG : emprunteeD;

            int& index =
                (oeil == "G") ? indexG : indexD;

            if (commande == "acquire")
            {
                if (empruntee)
                {
                    cout << " REFUSE\n";
                    silencieux++;
                }
                else
                {
                    cout << " OK " << index << '\n';
                    empruntee = true;
                }
            }
            else
            {
                if (!empruntee)
                {
                    cout << " REFUSE\n";
                    silencieux++;
                }
                else
                {
                    cout << " OK\n";
                    empruntee = false;
                    index = (index + 1) % k;
                }
            }
        }
        else if (commande == "wait")
        {
            if (trameOuverte)
            {
                cout << " REFUSE\n";
                journal++;
            }
            else
            {
                cout << " OK\n";
            }
        }
        else if (commande == "begin")
        {
            if (trameOuverte)
            {
                cout << " REFUSE\n";
                journal++;
            }
            else
            {
                cout << " OK\n";
                trameOuverte = true;
            }
        }
        else if (commande == "end")
        {
            string premier;
            cin >> premier;

            if (!trameOuverte)
            {
                cout << " AUCUNE REFUSE\n";
                journal++;
                continue;
            }

            bool projectionNulle = (premier == "-");

            int g = 0;
            int d = 0;

            if (!projectionNulle)
            {
                g = stoi(premier);
                cin >> d;
            }

            if (projectionNulle)
            {
                cout << " OK\n";
                trameOuverte = false;
                continue;
            }

            if (g == 1 && emprunteeG)
            {
                cout << " REFUSE ACQUISE G\n";
                journal++;
                trameOuverte = false;
                continue;
            }

            if (d == 1 && emprunteeD)
            {
                cout << " REFUSE ACQUISE D\n";
                journal++;
                trameOuverte = false;
                continue;
            }

            cout << " OK";

            bool avertG = (g == 0);
            bool avertD = (d == 0);

            if (avertG || avertD)
            {
                cout << " AVERT";

                if (avertG)
                {
                    cout << " G";
                    avertissements++;
                }

                if (avertD)
                {
                    cout << " D";
                    avertissements++;
                }
            }

            cout << '\n';

            trameOuverte = false;
        }
    }

    cout << "JOURNAL " << journal << '\n';
    cout << "AVERTISSEMENTS " << avertissements << '\n';
    cout << "SILENCIEUX " << silencieux << '\n';

    return 0;
}