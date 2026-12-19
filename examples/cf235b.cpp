#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long double len = 0, score = 0;
    for (int i = 0; i < n; ++i) {
        long double p;
        cin >> p;
        score += p * (2 * len + 1);
        len = p * (len + 1);
    }
    cout << fixed << setprecision(12) << score << '\n';
}
