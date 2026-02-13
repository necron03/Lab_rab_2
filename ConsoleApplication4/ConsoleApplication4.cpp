#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

class Graph {
public:
    int vertices;

    vector<vector<int>> adjList;

    Graph(int v) {
        if (v < 0) v = 0;
        vertices = v;
        adjList.resize(v + 1);
    }

    bool addEdge(int src, int dest) {
        if (src < 1 || src > vertices || dest < 1 || dest > vertices) {
            return false;
        }
        adjList[src].push_back(dest);
        return true;
    }

    string getAdjacencyString() const {
        ostringstream oss;
        for (int i = 1; i <= vertices; ++i) {
            oss << "Вершина " << i << ":";
            if (!adjList[i].empty()) oss << " ";
            for (size_t j = 0; j < adjList[i].size(); ++j) {
                oss << adjList[i][j];
                if (j + 1 < adjList[i].size()) oss << " ";
            }
            if (i < vertices) oss << "\n";
        }
        return oss.str();
    }

    void printGraph() const {
        cout << getAdjacencyString() << endl;
    }
};

struct TestResult {
    string name;
    bool ok;
    string message;
};

void printTestSummary(const vector<TestResult>& results) {
    cout << "=== Итог тестирования ===\n";
    int passed = 0;
    for (auto& r : results) {
        cout << r.name << ": " << (r.ok ? "PASS" : "FAIL");
        if (!r.ok) cout << " — " << r.message;
        cout << "\n";
        if (r.ok) ++passed;
    }
    cout << "Пройдено " << passed << " из " << results.size() << " тестов.\n";
}

vector<TestResult> runTests() {
    vector<TestResult> res;

    // Тест 1: Создание пустого графа (0 вершин)
    {
        Graph g(0);
        string expect = "";
        string got = g.getAdjacencyString();
        bool ok = (got == expect);
        res.push_back({ "Тест 1: Создание пустого графа", ok, ok ? "" : ("Ожидалось: <пусто>, получили: \"" + got + "\"") });
    }

    // Тест 2: Создание графа с 3 вершинами, без рёбер
    {
        Graph g(3);
        string expect = string("Вершина 1:\nВершина 2:\nВершина 3:");
        string got = g.getAdjacencyString();
        bool ok = (got == expect);
        res.push_back({ "Тест 2: Инициализация 3 вершин без рёбер", ok, ok ? "" : ("Ожидалось: \n" + expect + "\nПолучено:\n" + got) });
    }

    // Тест 3: Добавление одного ребра 1->2 в граф с 3 вершинами
    {
        Graph g(3);
        bool added = g.addEdge(1, 2);
        string expect = string("Вершина 1: 2\nВершина 2:\nВершина 3:");
        string got = g.getAdjacencyString();
        bool ok = (added && got == expect);
        res.push_back({ "Тест 3: Добавление одного ребра 1->2", ok, ok ? "" : ("added=" + string(added ? "true" : "false") + ", got:\n" + got) });
    }

    // Тест 4: Добавление нескольких рёбер
    {
        Graph g(8);
        g.addEdge(1, 3);
        g.addEdge(1, 7);
        g.addEdge(3, 1);
        g.addEdge(3, 4);
        g.addEdge(2, 4);
        g.addEdge(2, 5);
        g.addEdge(7, 3);
        g.addEdge(7, 8);
        g.addEdge(6, 4);
        g.addEdge(8, 6);

        string expect =
            "Вершина 1: 3 7\n"
            "Вершина 2: 4 5\n"
            "Вершина 3: 1 4\n"
            "Вершина 4:\n"
            "Вершина 5:\n"
            "Вершина 6: 4\n"
            "Вершина 7: 3 8\n"
            "Вершина 8: 6";
        string got = g.getAdjacencyString();
        bool ok = (got == expect);
        res.push_back({ "Тест 4: Добавление нескольких рёбер (8 вершин)", ok, ok ? "" : ("Ожидалось:\n" + expect + "\nПолучено:\n" + got) });
    }

    // Тест 5: Корректность вывода 
    {
        Graph g(4);
        g.addEdge(1, 2); g.addEdge(1, 3); g.addEdge(2, 4);
        string expect = "Вершина 1: 2 3\nВершина 2: 4\nВершина 3:\nВершина 4:";
        string got = g.getAdjacencyString();
        bool ok = (got == expect);
        res.push_back({ "Тест 5: Корректность вывода printGraph", ok, ok ? "" : ("Получено:\n" + got) });
    }

    // Тест 6: Обработка некорректных ребер (например 0->10)
    {
        Graph g(5);
        bool a1 = g.addEdge(0, 10);
        bool a2 = g.addEdge(2, 6);
        bool a3 = g.addEdge(6, 1);
        bool a4 = g.addEdge(1, 5);
        string expect = "Вершина 1: 5\nВершина 2:\nВершина 3:\nВершина 4:\nВершина 5:";
        string got = g.getAdjacencyString();
        bool ok = (!a1 && !a2 && !a3 && a4 && got == expect);
        string msg = "";
        if (!ok) {
            ostringstream oss;
            oss << "a1=" << a1 << ", a2=" << a2 << ", a3=" << a3 << ", a4=" << a4 << ", got:\n" << got;
            msg = oss.str();
        }
        res.push_back({ "Тест 6: Обработка некорректных рёбер", ok, msg });
    }

    return res;
}

int main() {
    setlocale(LC_ALL, "Russian");
    auto results = runTests();
    printTestSummary(results);

    cout << "\n=== Демонстрационный вывод графа (пример из задания) ===\n";
    Graph g(8);
    g.addEdge(1, 3);
    g.addEdge(1, 7);
    g.addEdge(3, 1);
    g.addEdge(3, 4);
    g.addEdge(2, 4);
    g.addEdge(2, 5);
    g.addEdge(7, 3);
    g.addEdge(7, 8);
    g.addEdge(6, 4);
    g.addEdge(8, 6);
    g.printGraph();

    return 0;
}