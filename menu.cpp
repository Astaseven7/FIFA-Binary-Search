#include "menu.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <limits>
#include <sstream>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

void tampilkanMenu(int totalData)
{
    cout << "\n================================================" << endl;
    cout << "              FIFA BINARY SEARCH" << endl;
    cout << "        Analisis Kompleksitas Algoritma" << endl;
    cout << "================================================" << endl;

    cout << "Dataset    : FIFA 17 - FIFA 23" << endl;
    cout << "Total Data : " << totalData << " records" << endl;

    cout << "\n------------------ MAIN MENU -------------------" << endl;
    cout << "[1] Binary Search Iteratif" << endl;
    cout << "[2] Binary Search Rekursif" << endl;
    cout << "[3] Bandingkan Kedua Algoritma" << endl;
    cout << "[4] Tampilkan Tabel Running Time" << endl;
    cout << "[5] Tampilkan Grafik Running Time" << endl;
    cout << "[0] Keluar" << endl;

    cout << "------------------------------------------------" << endl;
    cout << "Masukkan pilihan: ";
}

void tampilkanPlayer(const vector<Player>& data, int index)
{
    if (index != -1)
    {
        cout << "\nPlayer ditemukan!" << endl;
        cout << "ID        : " << data[index].id << endl;
        cout << "Name      : " << data[index].name << endl;
        cout << "Age       : " << data[index].age << endl;
        cout << "Overall   : " << data[index].overall << endl;
        cout << "Potential : " << data[index].potential << endl;
    }
    else
    {
        cout << "\nPlayer tidak ditemukan!" << endl;
    }
}

void simpanHasil(int n, int F, double timeIteratif, double timeRecursif)
{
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

        if (logFile)
        {
            cout << "\nHasil pengujian berhasil disimpan!" << endl;
        }
        else
        {
            cout << "\nGagal menyimpan hasil pengujian!" << endl;
        }
    }
    else
    {
        cout << "Gagal membuka file CSV!" << endl;
    }
}

void pengujian(const vector<Player>& data, int pilihan)
{
    int n, F;

    cout << "\nMasukkan jumlah data: ";

    if (!(cin >> n) || n <= 0 || n > (int)data.size())
    {
        cout << "Input size tidak valid!" << endl;

        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        return;
    }

    vector<Player> dataUji(
        data.begin(), data.begin() + n);

    cout << "Masukkan ID pemain: ";

    if (!(cin >> F))
    {
        cout << "ID tidak valid!" << endl;

        if (!cin.eof())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        return;
    }

    int resultIteratif = -1;
    int resultRecursif = -1;

    double timeIteratif = 0;
    double timeRecursif = 0;

    if (pilihan == 1 || pilihan == 3)
    {
        auto startIteratif = steady_clock::now();

        resultIteratif = binarySearchIteratif(dataUji, F);

        auto stopIteratif = steady_clock::now();

        timeIteratif = duration<double, nano>(
            stopIteratif - startIteratif).count();
    }

    if (pilihan == 2 || pilihan == 3)
    {
        auto startRecursif = steady_clock::now();

        resultRecursif = binarySearchRecursif(
            dataUji, 0, n - 1, F);

        auto stopRecursif = steady_clock::now();

        timeRecursif = duration<double, nano>(
            stopRecursif - startRecursif).count();
    }

    if (pilihan == 2)
    {
        tampilkanPlayer(dataUji, resultRecursif);
    }
    else
    {
        tampilkanPlayer(dataUji, resultIteratif);
    }

    cout << fixed << setprecision(2);

    cout << "\n========================================" << endl;
    cout << "       HASIL PENGUJIAN BINARY SEARCH" << endl;
    cout << "========================================" << endl;

    cout << "Input Size : " << n << endl;
    cout << "Target ID  : " << F << endl;

    if (pilihan == 1 || pilihan == 3)
    {
        cout << "Index Iteratif : " << resultIteratif << endl;
        cout << "Waktu Iteratif : " << timeIteratif << " ns" << endl;
    }

    if (pilihan == 2 || pilihan == 3)
    {
        cout << "Index Rekursif : " << resultRecursif << endl;
        cout << "Waktu Rekursif : " << timeRecursif << " ns" << endl;
    }

    cout << "========================================" << endl;

    if (pilihan == 3)
    {
        if (resultIteratif != resultRecursif)
        {
            cout << "Hasil pencarian berbeda!" << endl;
        }
        else
        {
            simpanHasil(n, F, timeIteratif, timeRecursif);
        }
    }
}

void tampilkanTabel()
{
    ifstream file("hasil_pengujian.csv");

    if (!file.is_open())
    {
        cout << "\nBelum ada hasil pengujian!" << endl;
        return;
    }

    string line;

    getline(file, line);

    cout << "\n============================================================" << endl;
    cout << "               TABEL PERBANDINGAN RUNNING TIME" << endl;
    cout << "============================================================" << endl;

    cout << left
         << setw(15) << "Input Size"
         << setw(15) << "Target ID"
         << setw(15) << "Iteratif (ns)"
         << setw(15) << "Rekursif (ns)"
         << endl;

    cout << "------------------------------------------------------------" << endl;

    while (getline(file, line))
    {
        stringstream ss(line);

        int n, F;
        double iteratif, rekursif;
        char koma1, koma2, koma3;

        if (ss >> n >> koma1 >> F
               >> koma2 >> iteratif
               >> koma3 >> rekursif
            && koma1 == ','
            && koma2 == ','
            && koma3 == ',')
        {
            cout << fixed << setprecision(2);

            cout << left
                 << setw(15) << n
                 << setw(15) << F
                 << setw(15) << iteratif
                 << setw(15) << rekursif
                 << endl;
        }
    }

    cout << "============================================================" << endl;

    file.close();
}

void tampilkanGrafik()
{
    cout << "\nMenampilkan grafik running time..." << endl;

    if (system("python grafik.py") != 0)
    {
        cout << "Gagal menampilkan grafik!" << endl;
    }
}