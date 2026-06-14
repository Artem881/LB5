#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
#include <windows.h>

using namespace std;

int simulateFIFO(const vector<int>& pages, int capacity) {
    unordered_set<int> s;
    vector<int> indexes; 
    int page_faults = 0;

    for (int page : pages) {
        if (s.size() < capacity) {
            if (s.find(page) == s.end()) {
                s.insert(page);
                page_faults++;
                indexes.push_back(page);
            }
        }
        else {
            if (s.find(page) == s.end()) {
                int val = indexes.front();
                indexes.erase(indexes.begin());
                s.erase(val);
                s.insert(page);
                indexes.push_back(page);
                page_faults++;
            }
        }
    }
    return page_faults;
}

int simulateLRU(const vector<int>& pages, int capacity) {
    unordered_set<int> s;
    unordered_map<int, int> indexes;
    int page_faults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];
        if (s.size() < capacity) {
            if (s.find(page) == s.end()) {
                s.insert(page);
                page_faults++;
            }
            indexes[page] = i;
        }
        else {
            if (s.find(page) == s.end()) {
                int lru = INT_MAX, val;
                for (auto it : s) {
                    if (indexes[it] < lru) {
                        lru = indexes[it];
                        val = it;
                    }
                }
                s.erase(val);
                s.insert(page);
                page_faults++;
            }
            indexes[page] = i;
        }
    }
    return page_faults;
}

int predictOptimal(const vector<int>& pages, const unordered_set<int>& s, int index) {
    int res = -1, farthest = index;
    for (int page : s) {
        int j;
        for (j = index; j < pages.size(); j++) {
            if (page == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    res = page;
                }
                break;
            }
        }
        if (j == pages.size()) return page;
    }
    return (res == -1) ? *s.begin() : res;
}

int simulateOptimal(const vector<int>& pages, int capacity) {
    unordered_set<int> s;
    int page_faults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];
        if (s.find(page) != s.end()) continue;

        if (s.size() < capacity) {
            s.insert(page);
            page_faults++;
        }
        else {
            int j = predictOptimal(pages, s, i + 1);
            s.erase(j);
            s.insert(page);
            page_faults++;
        }
    }
    return page_faults;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    vector<int> pages = { 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1 };
    int capacity = 3; 

    cout << "==================================================\n";
    cout << " ПОРІВНЯННЯ АЛГОРИТМІВ ЗАМІЩЕННЯ СТОРІНОК\n";
    cout << "==================================================\n";
    cout << "Послідовність запитів: ";
    for (int p : pages) cout << p << " ";
    cout << "\nКількість фреймів (пам'ять): " << capacity << "\n\n";

    int fifo_faults = simulateFIFO(pages, capacity);
    int lru_faults = simulateLRU(pages, capacity);
    int opt_faults = simulateOptimal(pages, capacity);

    cout << left << setw(20) << "Алгоритм" << "Кількість Page Faults (вивантажень)\n";
    cout << "--------------------------------------------------\n";
    cout << setw(20) << "FIFO" << fifo_faults << "\n";
    cout << setw(20) << "LRU" << lru_faults << "\n";
    cout << setw(20) << "Optimal" << opt_faults << "\n";
    cout << "==================================================\n";

    return 0;
}