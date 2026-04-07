#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int id;
    int value;
};

int main() {
    cout << "=== Example 1: Simple lambda addition ===" << endl;

    auto add = [](int a, int b) { return a + b; };
    cout << "3 + 5 = " << add(3, 5) << endl;

    cout << "\n=== Example 2: Capture by value [=] ===" << endl;
    int x = 10;
    auto lambda_val = [=]() {
        cout << "Inside lambda, x = " << x << endl;
        // x = 20; //  修改会报错
        return x + 5;
    };
    cout << "Lambda returns: " << lambda_val() << endl;
    cout << "Outside x = " << x << endl;

    cout << "\n=== Example 3: Capture by reference [&] ===" << endl;
    int y = 10;
    auto lambda_ref = [&]() { y += 5; };
    lambda_ref();
    cout << "Outside y after lambda = " << y << endl;

    cout << "\n=== Example 4: STL sort using lambda ===" << endl;
    vector<int> v = {3, 1, 4, 2};

    sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    cout << "Descending order: ";
    for (int n : v) cout << n << " ";
    cout << endl;

    cout << "\n=== Example 5: Lambda with explicit return type ===" << endl;
    auto divide = [](int a, int b) -> double { return double(a) / b; };
    cout << "5 / 2 = " << divide(5, 2) << endl;

    cout << "\n=== Example 6: Sorting a struct vector ===" << endl;
    vector<Node> nodes = {{1,50},{2,30},{3,50},{4,40}};

    // 结构体sort法
    sort(nodes.begin(), nodes.end(), [](const Node &a, const Node &b) {
        if (a.value != b.value) return a.value > b.value;
        return a.id < b.id;
    });

    cout << "Sorted nodes: ";
    for (auto &n : nodes)
        cout << n.id << ":" << n.value << " ";
    cout << endl;

    return 0;
}