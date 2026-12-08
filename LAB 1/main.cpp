#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <clocale>

using namespace std;

struct Truba { string name; double dlin, diam; bool remont; };
struct KS { string name; int cethi, rabot, klass; };

void cinClear() { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

int vInt(int a, int b, string msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= a && x <= b) { cinClear(); return x; }
        cout << "Ошибка: число от " << a << " до " << b << "\n";
        cinClear();
    }
}

double vDbl(double a, double b, string msg) {
    double x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= a && x <= b) { cinClear(); return x; }
        cout << "Ошибка: число от " << a << " до " << b << "\n";
        cinClear();
    }
}

bool vBool(string msg) {
    string s;
    while (true) {
        cout << msg << " (д/н): ";
        cin >> s; cinClear();
        if (s=="д"||s=="Д"||s=="да") return true;
        if (s=="н"||s=="Н"||s=="нет") return false;
        cout << "Ошибка: введите д или н\n";
    }
}

string vStr(string msg) {
    string s;
    while (true) {
        cout << msg;
        cin >> s; cinClear();
        if (!s.empty()) return s;
        cout << "Ошибка: не может быть пустым\n";
    }
}

void vTruba(Truba& t) {
    cout << "\n--- Труба ---\n";
    t.name = vStr("Название (км-отметка): ");
    t.dlin = vDbl(0.001, 100000, "Длина (км): ");
    t.diam = vDbl(0.1, 5000, "Диаметр (мм): ");
    t.remont = vBool("В ремонте");
}

void pTruba(const Truba& t) {
    cout << "\nТруба: " << t.name << "\nДлина: " << t.dlin << " км\nДиаметр: " << t.diam << " мм\nВ ремонте: " << (t.remont?"да":"нет") << "\n";
}

void vKS(KS& k) {
    cout << "\n--- КС ---\n";
    k.name = vStr("Название: ");
    k.cethi = vInt(1, 1000, "Количество цехов: ");
    k.rabot = vInt(0, k.cethi, "Цехов в работе: ");
    k.klass = vInt(1, 10, "Класс станции: ");
}

void pKS(const KS& k) {
    cout << "\nКС: " << k.name << "\nЦехов: " << k.cethi << "\nВ работе: " << k.rabot << "\nКласс: " << k.klass << "\n";
}

void remTruba(Truba& t) { t.remont = !t.remont; cout << "В ремонте: " << (t.remont?"да":"нет") << "\n"; }

void zapCeh(KS& k) {
    if (k.rabot >= k.cethi) { cout << "Все цеха работают\n"; return; }
    k.rabot++; cout << "Цех запущен. В работе: " << k.rabot << "\n";
}

void ostCeh(KS& k) {
    if (k.rabot <= 0) { cout << "Нет цехов в работе\n"; return; }
    k.rabot--; cout << "Цех остановлен. В работе: " << k.rabot << "\n";
}

const string F = "data.txt";

bool sov(const Truba& t, bool te, const KS& k, bool ke) {
    ofstream f(F);
    if (!f) { cout << "Ошибка записи\n"; return false; }
    f << te << "\n";
    if (te) f << t.name << "\n" << t.dlin << "\n" << t.diam << "\n" << t.remont << "\n";
    f << ke << "\n";
    if (ke) f << k.name << "\n" << k.cethi << "\n" << k.rabot << "\n" << k.klass << "\n";
    cout << "Сохранено в " << F << "\n";
    return true;
}

bool zag(Truba& t, bool& te, KS& k, bool& ke) {
    ifstream f(F);
    if (!f) { cout << "Файл не найден\n"; return false; }
    int fl; f >> fl; te = fl;
    if (te) { f >> t.name >> t.dlin >> t.diam >> fl; t.remont = fl; }
    f >> fl; ke = fl;
    if (ke) f >> k.name >> k.cethi >> k.rabot >> k.klass;
    cout << "Загружено из " << F << "\n";
    return true;
}

int menu() {
    cout << "\n1. Добавить трубу\n2. Добавить КС\n3. Просмотр\n4. Ремонт трубы\n5. Цех КС\n6. Сохранить\n7. Загрузить\n0. Выход\n> ";
    return vInt(0, 7, "");
}

int main() {
    setlocale(LC_ALL, "");
    Truba t; KS k; bool te = false, ke = false;
    while (true) {
        switch (menu()) {
        case 1: vTruba(t); te = true; break;
        case 2: vKS(k); ke = true; break;
        case 3:
            if (te) pTruba(t); else cout << "Труба не добавлена\n";
            if (ke) pKS(k); else cout << "КС не добавлена\n";
            break;
        case 4:
            if (!te) { cout << "Труба не добавлена\n"; break; }
            remTruba(t); break;
        case 5:
            if (!ke) { cout << "КС не добавлена\n"; break; }
            cout << "1. Запуск\n2. Останов\n> ";
            if (vInt(1, 2, "") == 1) zapCeh(k); else ostCeh(k);
            break;
        case 6: sov(t, te, k, ke); break;
        case 7: zag(t, te, k, ke); break;
        case 0: return 0;
        }
    }
}
