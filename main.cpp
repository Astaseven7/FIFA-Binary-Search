#include "binary.h"
#include "menu.h"
#include <iostream>
#include <limits>

using namespace std;

int main()
{
    vector<Player> data = readAllData("Dataset");

    if (data.empty())
    {
        cout << "Dataset kosong!" << endl;
        return 1;
    }

    sorting(data);

    int pilihan;

    while (true)
    {
        tampilkanMenu((int)data.size());

        if (!(cin >> pilihan))
        {
            if (cin.eof())
            {
                break;
            }

            cout << "Pilihan tidak valid!" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (pilihan)
        {
        case 1:
            pengujian(data, 1);
            break;

        case 2:
            pengujian(data, 2);
            break;

        case 3:
            pengujian(data, 3);
            break;

        case 4:
            tampilkanTabel();
            break;

        case 5:
            tampilkanGrafik();
            break;

        case 0:
            cout << "\nTerima kasih!" << endl;
            return 0;

        default:
            cout << "Pilihan tidak tersedia!" << endl;
        }
    }

    return 0;
}