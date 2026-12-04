#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Each cell remembers its ORIGINAL letter and whether it has been
// mirrored / water-reflected an odd number of times.
struct Cell {
    char letter;
    bool mirrored;
    bool watered;
};

using Matrix = vector<vector<Cell>>;

bool isLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

char mirror(char ch) {
    const string self = "AHIMOTUVWXYovwx";
    if (self.find(ch) != string::npos) return ch;

    switch (ch) {
        case 'b': return 'd';
        case 'd': return 'b';
        case 'p': return 'q';
        case 'q': return 'p';
        default: return '\0';
    }
}

char water(char ch) {
    const string self = "BCDEHIOXox";
    if (self.find(ch) != string::npos) return ch;

    switch (ch) {
        case 'P': return 'b';
        case 'b': return 'P';
        case 'd': return 'q';
        case 'q': return 'd';
        case 'M': return 'W';
        case 'W': return 'M';
        case 'p': return 'b';
        default: return '\0';
    }
}

Cell reflect(Cell cell, bool useMirror) {
    if (useMirror) cell.mirrored = !cell.mirrored;
    else cell.watered = !cell.watered;
    return cell;
}

// Valid if mirror-then-water OR water-then-mirror (from the original letter) gives a letter.
bool isValid(Cell cell) {
    char a = cell.letter, b = cell.letter;
    if (cell.mirrored) a = mirror(a);
    if (a != '\0' && cell.watered) a = water(a);
    if (cell.watered) b = water(b);
    if (b != '\0' && cell.mirrored) b = mirror(b);
    return a != '\0' || b != '\0';
}

void mirrorRight(Matrix& matrix) {
    for (auto& row : matrix) {
        vector<Cell> reflected;
        reflected.reserve(row.size());
        for (auto it = row.rbegin(); it != row.rend(); ++it) {
            reflected.push_back(reflect(*it, true));
        }
        row.insert(row.end(), reflected.begin(), reflected.end());
    }
}

void waterDown(Matrix& matrix) {
    const int rows = static_cast<int>(matrix.size());
    Matrix reflected;
    reflected.reserve(rows);
    for (int i = rows - 1; i >= 0; --i) {
        vector<Cell> row;
        row.reserve(matrix[i].size());
        for (Cell cell : matrix[i]) row.push_back(reflect(cell, false));
        reflected.push_back(std::move(row));
    }
    matrix.insert(matrix.end(), reflected.begin(), reflected.end());
}

void mirrorLeft(Matrix& matrix) {
    Matrix reflected;
    reflected.reserve(matrix.size());
    for (const auto& row : matrix) {
        vector<Cell> reflectedRow;
        reflectedRow.reserve(row.size());
        for (auto it = row.rbegin(); it != row.rend(); ++it) {
            reflectedRow.push_back(reflect(*it, true));
        }
        reflected.push_back(std::move(reflectedRow));
    }
    for (int i = 0; i < static_cast<int>(matrix.size()); ++i) {
        matrix[i].insert(matrix[i].begin(), reflected[i].begin(), reflected[i].end());
    }
}

void waterUp(Matrix& matrix) {
    Matrix reflected;
    reflected.reserve(matrix.size());
    for (auto it = matrix.rbegin(); it != matrix.rend(); ++it) {
        vector<Cell> row;
        row.reserve(it->size());
        for (Cell cell : *it) row.push_back(reflect(cell, false));
        reflected.push_back(std::move(row));
    }
    matrix.insert(matrix.begin(), reflected.begin(), reflected.end());
}

int rankOverReals(vector<vector<double>> matrix) {
    const int rows = static_cast<int>(matrix.size());
    const int cols = static_cast<int>(matrix[0].size());
    int rank = 0;
    const double epsilon = 1e-9;

    for (int col = 0; col < cols && rank < rows; ++col) {
        int pivot = rank;
        for (int row = rank + 1; row < rows; ++row) {
            if (fabs(matrix[row][col]) > fabs(matrix[pivot][col])) pivot = row;
        }
        if (fabs(matrix[pivot][col]) < epsilon) continue;

        swap(matrix[pivot], matrix[rank]);
        const double pivotValue = matrix[rank][col];
        for (int j = col; j < cols; ++j) matrix[rank][j] /= pivotValue;

        for (int row = 0; row < rows; ++row) {
            if (row == rank) continue;
            const double factor = matrix[row][col];
            if (fabs(factor) < epsilon) continue;
            for (int j = col; j < cols; ++j) {
                matrix[row][j] -= factor * matrix[rank][j];
            }
        }
        ++rank;
    }
    return rank;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read every token: rows, cols, the letters (with or without spaces), K is the last one.
    vector<string> tokens;
    string token;
    while (cin >> token) tokens.push_back(token);
    if (tokens.size() < 3) return 0;

    int rows = stoi(tokens[0]);
    int cols = stoi(tokens[1]);
    int rotations = stoi(tokens.back());
    string letters;
    for (size_t i = 2; i + 1 < tokens.size(); ++i) letters += tokens[i];

    if (static_cast<int>(letters.size()) != rows * cols) {
        cout << -1 << '\n';
        return 0;
    }
    for (char ch : letters) {
        if (!isLetter(ch)) {
            cout << -1 << '\n';
            return 0;
        }
    }

    Matrix matrix(rows, vector<Cell>(cols));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            matrix[i][j] = {letters[i * cols + j], false, false};
        }
    }

    for (int i = 0; i < rotations; ++i) {
        switch (i % 4) {
            case 0: mirrorRight(matrix); break;
            case 1: waterDown(matrix); break;
            case 2: mirrorLeft(matrix); break;
            case 3: waterUp(matrix); break;
        }
    }

    vector<vector<double>> binary(matrix.size(), vector<double>(matrix[0].size()));
    for (size_t i = 0; i < matrix.size(); ++i) {
        for (size_t j = 0; j < matrix[i].size(); ++j) {
            binary[i][j] = isValid(matrix[i][j]) ? 0.0 : 1.0;
        }
    }

    cout << rankOverReals(std::move(binary)) << '\n';
    return 0;
}
