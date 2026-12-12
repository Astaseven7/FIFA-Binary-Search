#include "binary.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <limits>

using namespace std;
using namespace std::chrono;

int main()
{
    vector<Player> data = readAllData("Dataset");

    if (data.empty())
    {
        cout << "Dataset kosong!" << endl;
        return 1;
    }

    cout << "Total data: " << data.size() << endl;
    sorting(data);

    while (true)
    {
        int n, F;

        cout << "\nMasukkan jumlah data: ";

        if (!(cin >> n) || n <= 0 || n > (int)data.size())
        {
            cout << "Input size tidak valid!" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        vector<Player> dataUji(
            data.begin(), data.begin() + n);

        cout << "Masukkan ID pemain: ";
        if (!(cin >> F))
        {
            cout << "ID tidak valid!" << endl;
            return 1;
        }

        auto startIteratif = steady_clock::now();
        int resultIteratif = binarySearchIteratif(dataUji, F);
        auto stopIteratif = steady_clock::now();

        double timeIteratif = duration<double, nano>(
                                  stopIteratif - startIteratif)
                                  .count();

        auto startRecursif = steady_clock::now();
        int resultRecursif = binarySearchRecursif(dataUji, 0, n - 1, F);
        auto stopRecursif = steady_clock::now();

        double timeRecursif = duration<double, nano>(
                                  stopRecursif - startRecursif)
                                  .count();

        if (resultIteratif != -1)
        {
            cout << "\nPlayer ditemukan!" << endl;
            cout << "ID: " << dataUji[resultIteratif].id << endl;
            cout << "Name: " << dataUji[resultIteratif].name << endl;
            cout << "Age: " << dataUji[resultIteratif].age << endl;
            cout << "Overall: " << dataUji[resultIteratif].overall << endl;
            cout << "Potential: " << dataUji[resultIteratif].potential << endl;
        }
        else
        {
            cout << "Player tidak ditemukan!" << endl;
        }

        if (resultIteratif != resultRecursif)
        {
            cout << "Hasil pencarian berbeda!" << endl;
        }

        cout << fixed << setprecision(2);

        cout << "\n====================================" << endl;
        cout << "HASIL PENGUJIAN BINARY SEARCH" << endl;
        cout << "====================================" << endl;

        cout << "Input Size       : " << n << endl;
        cout << "Target ID        : " << F << endl;

        cout << "Index Iteratif   : " << resultIteratif << endl;
        cout << "Index Rekursif   : " << resultRecursif << endl;

        cout << "Waktu Iteratif   : " << timeIteratif << " ns" << endl;
        cout << "Waktu Rekursif   : " << timeRecursif << " ns" << endl;

        cout << "====================================" << endl;

        ofstream logFile("hasil_pengujian.csv", ios::app);

        if (logFile.is_open())
        {
            logFile.seekp(0, ios::end);

            if (logFile.tellp() == 0)
            {
                logFile << "InputSize,TargetID,Iteratif,Rekursif\n";
            }

            logFile << n << ","
                    << F << ","
                    << timeIteratif << ","
                    << timeRecursif << endl;

            logFile.close();

            cout << "Hasil pengujian berhasil disimpan!" << endl;
        }
        else
        {
            cout << "Gagal menyimpan hasil pengujian!" << endl;
        }

        char repeat;

        cout << "\nIngin melakukan pengujian lagi? (y/n): ";

        if (!(cin >> repeat) || (repeat != 'y' && repeat != 'Y'))
        {
            break;
        }
    }
    cout << "\nTerima kasih!" << endl;
    return 0;
}