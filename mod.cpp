// 快速幂模运算 (x^y) mod z
// 支持 64-bit 无符号整数输入，使用 unsigned __int128 在乘法时防止溢出。
// 使用示例：在命令行中输入三个非负整数 x y z，程序输出 (x^y) mod z。

#include <bits/stdc++.h>
using std::cerr;
using std::cin;
using std::cout;
using std::string;
using u128 = unsigned __int128;

// 防溢出的模乘：(a * b) % mod
static unsigned long long modmul(unsigned long long a, unsigned long long b, unsigned long long mod)
{
    if (mod == 0)
        return 0; // 未定义情形，但保守处理
    return (unsigned long long)((u128)a * b % mod);
}

// 快速幂模：计算 (base^exp) % mod
static unsigned long long modpow(unsigned long long base, unsigned long long exp, unsigned long long mod)
{
    if (mod == 1)
        return 0;
    unsigned long long result = 1 % mod;
    base %= mod;
    while (exp)
    {
        if (exp & 1ULL)
            result = modmul(result, base, mod);
        base = modmul(base, base, mod);
        exp >>= 1ULL;
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "请输入三个非负整数 x y z，计算 (x^y) mod z：\n";
    unsigned long long x, y, z;
    if (!(cin >> x >> y >> z))
    {
        cerr << "请提供三个非负整数 x y z，例如：2 10 1000\n";
        return 1;
    }
    if (z == 0)
    {
        cerr << "模 z 必须大于 0\n";
        return 2;
    }

    cout << modpow(x, y, z) << '\n';
    return 0;
}
