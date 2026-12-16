#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include "binary.h"

void tampilkanMenu(int totalData);

void tampilkanPlayer(const vector<Player>& data, int index);

void pengujian(const vector<Player>& data, int pilihan);

int maksimalIterasi(int n);

string tentukanCase(int iterasi, int maksimum, int hasil);

void simpanHasil(int n, int F, const string& jenisCase,
                 double timeIteratif, double timeRecursif,
                 int iterasiIteratif, int iterasiRecursif);

void tampilkanTabel();

void tampilkanGrafik();

#endif