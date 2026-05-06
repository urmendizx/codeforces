#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;

    vector<pair<string, int>> rounds(n);
    unordered_map<string, int> final_scores;

    for (int i = 0; i < n; ++i) { // Leer datos y calcular el score final de cada jugador
        cin >> rounds[i].first >> rounds[i].second;
        final_scores[rounds[i].first] += rounds[i].second;
    }

    // Encontrar la puntuación máxima final
    int max_score = -1e9; 
    for (const auto& p : final_scores) {
        max_score = max(max_score, p.second);
    }

    // Simular de nuevo para ver quién llega a puntuación máxima primero
    unordered_map<string, int> current_scores;
    for (int i = 0; i < n; ++i) {
        string name = rounds[i].first;
        current_scores[name] += rounds[i].second;

        if (final_scores[name] == max_score && current_scores[name] >= max_score) {
            cout << name << endl;
            break; 
        }
    }

    return 0;
}