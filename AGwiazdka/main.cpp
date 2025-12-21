#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <queue>
#include <set>
#include "include/Robot.h"
using namespace std;

// drukowanie wyniku kolorowym tekstem

string kolor(int val) {
    switch(val) {
        case 0: return "\033[97m";
        case 5: return "\033[31m";
        case 3: return "\033[32m";
        default: return "\033[0m";
    }
}

string reset = "\033[0m";

void drukujGrid(const vector<vector<int>>& grid) {
    for (int i = grid.size() - 1; i >= 0; i--) {
        for (int j = 0; j < grid[i].size(); j++) {
            cout << kolor(grid[i][j]) << grid[i][j] << " " << reset;
        }
        cout << endl;
    }
}

// heurestyka

double heurestyka_f(int poz_x, int poz_y, int cel_x, int cel_y){
        return sqrt(pow(poz_x - cel_x, 2) + pow(poz_y - cel_y, 2));
    }

Robot* AGwiazdka(vector<vector<int>>&grid, int startX, int startY, int celX, int celY){
    vector<vector<double>> najtaniej(20, vector<double>(20, 1e9));
    auto cmp = [](Robot* a, Robot* b){
        return a->getPelenKoszt() > b->getPelenKoszt();
    };
    priority_queue<Robot*, vector<Robot*>, decltype(cmp)>doSprawdzenia(cmp);
    set<pair<int,int>> odwiedzone;

    Robot* start = new Robot(
        startX,
        startY,
        0,
        heurestyka_f(startX, startY, celX, celY)
    );

    doSprawdzenia.push(start);
    najtaniej[startX][startY] = 0;

    while(!doSprawdzenia.empty())
    {
        Robot* current = doSprawdzenia.top();
        doSprawdzenia.pop();

        if(current->getX() == celX && current->getY() == celY)
            return current;

        odwiedzone.insert({current->getX(), current->getY()});
        int kierunek_x[4] = {1,-1,0,0};
        int kierunek_y[4] = {0,0,1,-1};

        for(int i = 0; i < 4; i++)
        {
            int nowy_x = current->getX() + kierunek_x[i];
            int nowy_y = current->getY() + kierunek_y[i];

            if(nowy_x < 0 || nowy_y < 0 || nowy_x >=20 || nowy_y>=20) continue;
            if (grid[nowy_x][nowy_y]==5)continue;
            if(odwiedzone.count({nowy_x, nowy_y})) continue;

            double koszt = current->getKoszt() + 1;
            if(koszt >= najtaniej[nowy_x][nowy_y]) continue;
            najtaniej[nowy_x][nowy_y] = koszt;
            double heurestyka = heurestyka_f(nowy_x, nowy_y, celX, celY);

            Robot* child = new Robot(nowy_x, nowy_y, koszt, heurestyka);
            current->addChild(child);
            doSprawdzenia.push(child);
        }
    }
    return nullptr;
}

void oznaczTrase(vector<vector<int>>& grid, Robot* goal)
{
    Robot* current = goal;
    while(current)
    {
        grid[current->getX()][current->getY()] = 3;
        current = current->getParent();
    }
}

int main()
{
    ifstream plik("grid.txt");
    if (!plik.is_open()){
        cout << "Blad: Nie mozna otworzyc pliku" << endl;
        return 1;
    }

    int n = 20, m = 20;
    vector<vector<int>> grid(n, vector<int>(m));

    for (int i=0; i<n; i++){
        for(int j=0; j<m;j++){
            if(!(plik>>grid[i][j])){
                cout << "Blad: Problem wczytywania elementu" << endl;
                return 1;
            }
        }
    }

    cout << "ORYGINALNY GRID:\n";
    drukujGrid(grid);

    Robot* cel = AGwiazdka(grid, 0,0,19,19);
    if(cel)
        oznaczTrase(grid, cel);
    else
        cout << "Nie znaleziono trasy!\n";
    cout<< "\nGrid po znalezieniu trasy:\n";
    drukujGrid(grid);
    return 0;
}
