#include <iostream>
#include <string>

using namespace std;

int main()
{
    string mode;
    int t;

    cin >> mode >> t;

    string signes;

    if (t > 0)
    {
        cin >> signes;
    }

    bool trameOuverte = false;

    int rendues = 0;
    int perdues = 0;
    int erreurs = 0;

    int premierRefus = -1;

    for (int i = 0; i < t; i++)
    {
        bool rendre = false;

        string waitResult;
        string beginResult;
        string renduResult = "NON";
        string endResult = "-";

        char signe = signes[i];

        if (trameOuverte)
        {
            waitResult = "REFUSE";
            erreurs++;

            if (premierRefus == -1)
            {
                premierRefus = i + 1;
            }
        }
        else
        {
            waitResult = "OK";

            if (signe == '1')
            {
                rendre = true;
            }
        }

        if (trameOuverte)
        {
            beginResult = "REFUSE";
            erreurs++;
        }
        else
        {
            beginResult = "OK";
            trameOuverte = true;
        }

        if (rendre)
        {
            renduResult = "OUI";
            rendues++;
        }
        else if (signe == '1')
        {
            perdues++;
        }

        bool appelerEnd = false;

        if (mode == "TOUJOURS")
        {
            appelerEnd = true;
        }
        else
        {
            if (rendre)
            {
                appelerEnd = true;
            }
        }

        if (appelerEnd)
        {
            if (trameOuverte)
            {
                endResult = "OK";
                trameOuverte = false;
            }
            else
            {
                endResult = "REFUSE";
                erreurs++;
            }
        }

        cout << i + 1 << " "
             << waitResult << " "
             << beginResult << " "
             << renduResult << " "
             << endResult << '\n';
    }

    cout << "RENDUES " << rendues << '\n';
    cout << "PERDUES " << perdues << '\n';
    cout << "ERREURS " << erreurs << '\n';

    if (premierRefus == -1)
    {
        cout << "PREMIER REFUS AUCUN\n";
    }
    else
    {
        cout << "PREMIER REFUS " << premierRefus << '\n';
    }

    return 0;
}