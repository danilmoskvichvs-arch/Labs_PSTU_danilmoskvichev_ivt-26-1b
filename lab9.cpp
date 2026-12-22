#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const string F1 = "/tmp/F1.txt";
const string F2 = "/tmp/F2.txt";

void createF1() {
    ofstream f(F1);
    f << "Первая строка текста\n"
      << "Вторая строка заканчивается на А\n"
      << "Третья строка без буквы\n"
      << "Четвертая строка тоже на А\n"
      << "Пятая строка обычная\n"
      << "Шестая строка содержит А и заканчивается на А\n"
      << "Седьмая строка\n"
      << "Восьмая строка заканчивается на А\n"
      << "Девятая строка с буквой А\n"
      << "Десятая строка заканчивается на А\n"
      << "Одиннадцатая строка\n"
      << "Двенадцатая строка заканчивается на А\n";
    f.close();
}

void printFile(const string& name) {
    ifstream f(name);
    string s;
    int i = 1;
    cout << "\n--- " << name << " ---\n";
    while (getline(f, s)) {
        cout << i << ": " << s << "\n";
        i++;
    }
    f.close();
}

bool endsWithA(const string& s) {
    if (s.size() < 2) return false;
    unsigned char last = s[s.size() - 1];
    unsigned char prev = s[s.size() - 2];
    return prev == 0xD0 && last == 0x90;
}

void copyLines(int N1, int N2) {
    ifstream fin(F1);
    ofstream fout(F2);
    string s;
    int num = 0;
    while (getline(fin, s)) {
        num++;
        if (num < N1 || num > N2) continue;
        if (endsWithA(s))
            fout << s << "\n";
    }
    fin.close();
    fout.close();
}

int countA(const string& s) {
    int cnt = 0;
    for (size_t i = 0; i + 1 < s.size(); i++) {
        if ((unsigned char)s[i] == 0xD0 && (unsigned char)s[i + 1] == 0x90)
            cnt++;
    }
    return cnt;
}

int maxA() {
    ifstream f(F2);
    string s;
    int num = 0, best = 0, bestNum = -1;
    while (getline(f, s)) {
        num++;
        int cnt = countA(s);
        if (cnt > best) {
            best = cnt;
            bestNum = num;
        }
    }
    f.close();
    return bestNum;
}

int main() {
    int N1, N2;
    cout << "Введите N1: ";
    cin >> N1;
    cout << "Введите N2: ";
    cin >> N2;

    createF1();
    printFile(F1);
    copyLines(N1, N2);
    printFile(F2);

    int n = maxA();
    if (n == -1)
        cout << "\nВ F2 нет строк с буквой А.\n";
    else
        cout << "\nСтрока с максимумом букв А в F2: " << n << "\n";

    return 0;
}
