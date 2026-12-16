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

void tampilkanPlayer(const vector<Player> &data, int index)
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


int maksimalIterasi(int n)
{
    int maksimum = 0;

    while (n > 0)
    {
        n = n / 2;
        maksimum++;
    }

    return maksimum;
}


string tentukanCase(int iterasi, int maksimum, int hasil)
{
    if (iterasi == 1 && maksimum == 1 && hasil != -1)
    {
        return "Best & Worst Case";
    }

    if (iterasi == 1 && hasil != -1)
    {
        return "Best Case";
    }

    if (iterasi == maksimum)
    {
        return "Worst Case";
    }

    return "Other Case";
}




void simpanHasil(int n, int F, const string& jenisCase,
                 double timeIteratif, double timeRecursif,
                 int iterasiIteratif, int iterasiRecursif)
{
    ofstream logFile("hasil_pengujian.csv", ios::app);

    if (logFile.is_open())
    {
        logFile.seekp(0, ios::end);

        if (logFile.tellp() == 0)
        {
            logFile << "InputSize,TargetID,Case,Iteratif,Rekursif,IterasiIteratif,IterasiRekursif\n";
        }

        logFile << fixed << setprecision(2)
                << n << ","
                << F << ","
                << jenisCase << ","
                << timeIteratif << ","
                << timeRecursif << ","
                << iterasiIteratif << ","
                << iterasiRecursif << endl;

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

    cout << "\nID terkecil : " << dataUji.front().id << endl;
    cout << "ID tengah   : " << dataUji[(n - 1) / 2].id << endl;
    cout << "ID terbesar : " << dataUji.back().id << endl;

    cout << "\nMasukkan ID pemain: ";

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

    int iterasiIteratif = 0;
    int iterasiRecursif = 0;

    double timeIteratif = 0;
    double timeRecursif = 0;

    int maksimum = maksimalIterasi(n);

    if (pilihan == 1 || pilihan == 3)
    {
        auto startIteratif = steady_clock::now();

        resultIteratif = binarySearchIteratif(
            dataUji, F, iterasiIteratif);

        auto stopIteratif = steady_clock::now();

        timeIteratif = duration<double, nano>(
            stopIteratif - startIteratif).count();
    }

    if (pilihan == 2 || pilihan == 3)
    {
        auto startRecursif = steady_clock::now();

        resultRecursif = binarySearchRecursif(
            dataUji, 0, n - 1, F, iterasiRecursif);

        auto stopRecursif = steady_clock::now();

        timeRecursif = duration<double, nano>(
            stopRecursif - startRecursif).count();
    }

    string jenisCase;

    if (pilihan == 2)
    {
        tampilkanPlayer(dataUji, resultRecursif);

        jenisCase = tentukanCase(
            iterasiRecursif, maksimum, resultRecursif);
    }
    else
    {
        tampilkanPlayer(dataUji, resultIteratif);

        jenisCase = tentukanCase(
            iterasiIteratif, maksimum, resultIteratif);
    }

    cout << fixed << setprecision(2);

    cout << "\n========================================" << endl;
    cout << "       HASIL PENGUJIAN BINARY SEARCH" << endl;
    cout << "========================================" << endl;

    cout << "Input Size       : " << n << endl;
    cout << "Target ID        : " << F << endl;
    cout << "Case             : " << jenisCase << endl;
    cout << "Maksimal Iterasi : " << maksimum << endl;

    if (pilihan == 1 || pilihan == 3)
    {
        cout << "\nIndex Iteratif   : " << resultIteratif << endl;
        cout << "Waktu Iteratif   : " << timeIteratif << " ns" << endl;
        cout << "Iterasi Iteratif : " << iterasiIteratif << endl;
    }

    if (pilihan == 2 || pilihan == 3)
    {
        cout << "\nIndex Rekursif   : " << resultRecursif << endl;
        cout << "Waktu Rekursif   : " << timeRecursif << " ns" << endl;
        cout << "Iterasi Rekursif : " << iterasiRecursif << endl;
    }

    cout << "========================================" << endl;

    if (pilihan == 3)
    {
        if (resultIteratif != resultRecursif ||
            iterasiIteratif != iterasiRecursif)
        {
            cout << "Hasil pengujian berbeda!" << endl;
        }
        else
        {
            simpanHasil(n, F, jenisCase,
                        timeIteratif, timeRecursif,
                        iterasiIteratif, iterasiRecursif);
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

    cout << "\n" << string(106, '=') << endl;
    cout << "                       TABEL PERBANDINGAN RUNNING TIME" << endl;
    cout << string(106, '=') << endl;

    cout << left
         << setw(15) << "Input Size"
         << setw(15) << "Target ID"
         << setw(22) << "Case"
         << setw(15) << "Iteratif (ns)"
         << setw(15) << "Rekursif (ns)"
         << setw(12) << "Iterasi I"
         << setw(12) << "Iterasi R"
         << endl;

    cout << string(106, '-') << endl;

    while (getline(file, line))
    {
        stringstream ss(line);

        string n, F, jenisCase;
        string iteratif, rekursif;
        string iterasiIteratif, iterasiRecursif;

        if (getline(ss, n, ',') &&
            getline(ss, F, ',') &&
            getline(ss, jenisCase, ',') &&
            getline(ss, iteratif, ',') &&
            getline(ss, rekursif, ',') &&
            getline(ss, iterasiIteratif, ',') &&
            getline(ss, iterasiRecursif, ','))
        {
            cout << left
                 << setw(15) << n
                 << setw(15) << F
                 << setw(22) << jenisCase
                 << setw(15) << iteratif
                 << setw(15) << rekursif
                 << setw(12) << iterasiIteratif
                 << setw(12) << iterasiRecursif
                 << endl;
        }
    }

    cout << string(106, '=') << endl;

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