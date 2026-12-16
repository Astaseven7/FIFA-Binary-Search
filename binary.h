#ifndef BINARY_SEARCH_H_INCLUDED
#define BINARY_SEARCH_H_INCLUDED
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Player
{
    int id;
    string name;
    int age;
    int overall;
    int potential;
};

vector<Player> readData(string nameFile);
vector<Player> readAllData(string folder);

void sorting(vector<Player>& data);
int binarySearchIteratif(const vector<Player>& data, int F, int& iterasi);
int binarySearchRecursif(const vector<Player>& data, int low, int high, int F, int& iterasi);
#endif