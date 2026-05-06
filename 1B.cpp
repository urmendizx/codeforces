#include <iostream>
#include <string>
#include <algorithm>

class SpreadsheetConverter {
public:
    static std::string transform(const std::string& coordinate) { // Procesa una coordenada y la convierte al sistema opuesto.
        if (is_rxcy_format(coordinate)) {
            return rxcy_to_excel(coordinate);
        }
        return excel_to_rxcy(coordinate);
    }

private:
    static bool is_rxcy_format(const std::string& s) { // Determina si el formato es RXCY.
        if (s[0] != 'R' || !isdigit(s[1])) return false;
        size_t c_pos = s.find('C', 1);
        return c_pos != std::string::npos && c_pos > 1 && isdigit(s[c_pos + 1]);
    }

    static std::string rxcy_to_excel(const std::string& s) { // Convierte el formato de rxcy a excel
        size_t c_pos = s.find('C');
        long long row = std::stoll(s.substr(1, c_pos - 1));
        long long col = std::stoll(s.substr(c_pos + 1));

        return column_to_letters(col) + std::to_string(row);
    }

    static std::string excel_to_rxcy(const std::string& s) { // Convierte el formato de excel a rxcy
        std::string letters, digits;
        for (char c : s) {
            if (isalpha(c)) letters += c;
            else digits += c;
        }

        return "R" + digits + "C" + std::to_string(letters_to_column(letters));
    }

    static std::string column_to_letters(long long n) { // Convierte la representacion de la columna de numero a letra
        std::string res = "";
        while (n > 0) {
            long long rem = (n - 1) % 26;
            res += (char)('A' + rem);
            n = (n - 1) / 26;
        }
        std::reverse(res.begin(), res.end());
        return res;
    }

    static long long letters_to_column(const std::string& s) { // Convierte la representacion de la columna de numero a letra
        long long res = 0;
        for (char c : s) {
            res = res * 26 + (c - 'A' + 1);
        }
        return res;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n;
    if (!(std::cin >> n)) return 0;

    while (n--) {
        std::string coord;
        std::cin >> coord;
        std::cout << SpreadsheetConverter::transform(coord) << "\n";
    }

    return 0;
}