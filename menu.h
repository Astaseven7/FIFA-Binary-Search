#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include "binary.h"

void tampilkanMenu(int totalData);
void tampilkanPlayer(const vector<Player> &data, int index);
void pengujian(const vector<Player> &data, int pilihan);
void simpanHasil(int n, int F,
                 double timeIteratif,
                 double timeRecursif);
void tampilkanTabel();
void tampilkanGrafik();

#endif