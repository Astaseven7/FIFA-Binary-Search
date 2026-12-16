#include "binary.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <chrono>

using namespace std;
namespace fs = std::chrono;


vector<Player> readData(string nameFile) {
    vector<Player> data;
    ifstream file(nameFile);

    string line;
    string temp;

    if (!file.is_open()) {
        cout << "File gagal dibuka: " << nameFile << endl;
        return data;
    }

    getline(file, line);

    int skipped = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        Player P;

        try {
            getline(ss, temp, ',');
            P.id = stoi(temp);

            getline(ss, P.name, ',');

            getline(ss, temp, ',');
            P.age = stoi(temp);

            getline(ss, temp, ',');
            getline(ss, temp, ',');
            getline(ss, temp, ',');

            getline(ss, temp, ',');
            P.overall = stoi(temp);

            getline(ss, temp, ',');
            P.potential = stoi(temp);

            data.push_back(P);
        }
        catch (...) {
            skipped++;
        }
    }
    file.close();

    cout << "Baris dilewati: " << skipped << endl;
    return data;
}




vector<Player> readAllData(string folder) {
    vector<Player> allData;

    for (int i = 17; i <= 23; i++) {
        string nameFile = folder + "/FIFA" + to_string(i) + "_official_data.csv";
        vector<Player> data = readData(nameFile);

        allData.insert(
            allData.end(),
            data.begin(),
            data.end()
        );
        cout << "FIFA " << i << ": " << data.size() << " data terbaca" << endl;
    }
    return allData;
} 



void sorting(vector<Player>& data) {
    sort(data.begin(), data.end(), 
        [](const Player& a, const Player& b) {
            return a.id < b.id;
        }
    );
}




int binarySearchIteratif(const vector<Player>& data, int F, int& iterasi)
{
    int low = 0;
    int high = (int)data.size() - 1;

    while (low <= high)
    {
        iterasi++;

        int mid = low + ((high - low) / 2);

        if (data[mid].id == F)
        {
            return mid;
        }

        if (data[mid].id < F)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}



int binarySearchRecursif(const vector<Player>& data, int low, int high, int F, int& iterasi)
{
    if (low <= high)
    {
        iterasi++;

        int mid = low + ((high - low) / 2);

        if (data[mid].id == F)
        {
            return mid;
        }

        if (data[mid].id > F)
        {
            return binarySearchRecursif(
                data, low, mid - 1, F, iterasi);
        }
        return binarySearchRecursif(
            data, mid + 1, high, F, iterasi);
    }

    return -1;
}

