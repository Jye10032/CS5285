// ...existing code...
// 计算 RSA 私钥 d，已知素数 p, q 和公钥指数 e
// 用法：在一行输入 p q e（十进制），输出 n, phi(n), d（若存在）
#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>

using boost::multiprecision::cpp_int;

// 扩展欧几里得（迭代），返回 (g, x, y) 满足 a*x + b*y = g = gcd(a,b)
static std::tuple<cpp_int, cpp_int, cpp_int> extgcd(cpp_int a, cpp_int b)
{
    cpp_int old_r = a, r = b;
    cpp_int old_s = 1, s = 0;
    cpp_int old_t = 0, t = 1;
    while (r != 0)
    {
        cpp_int q = old_r / r;
        cpp_int tmp;
        tmp = old_r - q * r;
        old_r = r;
        r = tmp;
        tmp = old_s - q * s;
        old_s = s;
        s = tmp;
        tmp = old_t - q * t;
        old_t = t;
        t = tmp;
    }
    return {old_r, old_s, old_t};
}

// 计算 e 关于 phi 的模逆 d（若存在），否则返回 false
static bool modinv(const cpp_int &e, const cpp_int &phi, cpp_int &d_out)
{
    auto [g, x, y] = extgcd(e, phi);
    if (g != 1 && g != -1)
        return false;
    cpp_int d = x % phi;
    if (d < 0)
        d += phi;
    d_out = d;
    return true;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    cpp_int p, q, e;
    if (!(std::cin >> p >> q >> e))
    {
        std::cerr << "用法: 输入 p q e（十进制），例如：61 53 17\n";
        return 1;
    }

    if (p <= 1 || q <= 1)
    {
        std::cerr << "错误：p 和 q 应为大于1的整数（通常为素数）。\n";
        return 2;
    }

    cpp_int n = p * q;
    cpp_int phi = (p - 1) * (q - 1);

    std::cout << "n = p * q = " << n << "\n";
    std::cout << "phi(n) = (p-1)*(q-1) = " << phi << "\n";

    cpp_int d;
    if (!modinv(e, phi, d))
    {
        std::cout << "逆元不存在：gcd(e, phi(n)) != 1，无法求 d\n";
        return 0;
    }

    std::cout << "d (modular inverse of e mod phi) = " << d << "\n";
    return 0;
}