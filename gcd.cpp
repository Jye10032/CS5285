#include <iostream>
#include <cstdint>

using int64 = long long;

static int64 euclid_gcd(int64 a, int64 b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int64 a, b;
    if (!(std::cin >> a >> b)) {
        std::cerr << "用法: 输入两个整数 a b\n";
        return 1;
    }
    std::cout << euclid_gcd(a, b) << '\n';
    return 0;
}