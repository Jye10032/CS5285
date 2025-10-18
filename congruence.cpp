// 计算同余关系与解线性同余方程 ax ≡ b (mod m)
// 用法：
// 1) 检查同余：输入 1 a b m    （判断 a ≡ b (mod m)）
// 2) 解方程：输入 2 a b m    （求 ax ≡ b (mod m) 的所有解）
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>

using int64 = long long;

struct EGResult
{
    int64 g, x, y;
};

static EGResult extgcd(int64 a, int64 b)
{
    int64 x0 = 1, y0 = 0;
    int64 x1 = 0, y1 = 1;
    while (b != 0)
    {
        int64 q = a / b;
        int64 r = a - q * b;
        a = b;
        b = r;
        int64 nx = x0 - q * x1;
        x0 = x1;
        x1 = nx;
        int64 ny = y0 - q * y1;
        y0 = y1;
        y1 = ny;
    }
    return {a, x0, y0}; // a = g, x0*a0 + y0*b0 = g
}

static int64 norm_mod(int64 v, int64 m)
{
    if (m <= 0)
        return v;
    v %= m;
    if (v < 0)
        v += m;
    return v;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int mode;
    if (!(std::cin >> mode))
    {
        std::cerr << "请先输入模式：1(检查同余) 或 2(解线性同余)。\n";
        return 1;
    }

    // ...existing code...
    int64 a, b, m;
    if (!(std::cin >> a >> b >> m))
    {
        std::cerr << "请输入三个整数 a b m（且 m > 0）。\n";
        return 1;
    }
    if (m <= 0)
    {
        std::cerr << "模 m 必须为正整数。\n";
        return 2;
    }
    if (m == 0)
    {
        std::cerr << "模 m 不能为 0。\n";
        return 2;
    }
    if (m < 0)
        m = -m; // 用绝对值作为模
                // ...existing code...
    if (mode == 1)
    {
        int64 ra = norm_mod(a, m);
        int64 rb = norm_mod(b, m);
        std::cout << a << " mod " << m << " = " << ra << "\n";
        std::cout << b << " mod " << m << " = " << rb << "\n";
        if (ra == rb)
            std::cout << "结论：成立，" << a << " ≡ " << b << " (mod " << m << ")\n";
        else
            std::cout << "结论：不成立，" << a << " !≡ " << b << " (mod " << m << ")\n";
        return 0;
    }

    if (mode == 2)
    {
        // 求 ax ≡ b (mod m)
        EGResult eg = extgcd(std::llabs(a), std::llabs(m));
        int64 g = eg.g;
        // 注意：extgcd 用于正数，符号处理下面用 norm
        if (b % g != 0)
        {
            std::cout << "无解（gcd(" << a << "," << m << ") = " << g << "，但 " << b << " 不被 " << g << " 整除）\n";
            return 0;
        }
        // 将方程化为 a' x ≡ b' (mod m')，其中 a' = a/g, b' = b/g, m' = m/g
        int64 a_sign = (a < 0) ? -1 : 1;
        int64 m_sign = (m < 0) ? -1 : 1;
        int64 a_abs = std::llabs(a);
        int64 m_abs = std::llabs(m);
        int64 a1 = a_abs / g;
        int64 b1 = b / g;
        int64 m1 = m_abs / g;

        // extgcd(a_abs, m_abs) 给出 x0, y0 满足 a_abs*x0 + m_abs*y0 = g
        // 所以 a1 * x0 ≡ 1 (mod m1) ，逆元为 x0 mod m1（注意符号）
        EGResult eg2 = extgcd(a1, m1);   // gcd(a1,m1)=1
        int64 inv = norm_mod(eg2.x, m1); // a1 * inv ≡ 1 (mod m1)
        int64 x0 = norm_mod((inv * norm_mod(b1, m1)), m1);

        // 所有解： x ≡ x0 (mod m1)，共有 g 个互不等价解： x0 + k*m1, k=0..g-1
        std::vector<int64> sols;
        sols.reserve(g);
        for (int64 k = 0; k < g; ++k)
        {
            int64 sol = norm_mod(x0 + k * m1, m_abs);
            sols.push_back(sol);
        }
        std::sort(sols.begin(), sols.end());
        sols.erase(std::unique(sols.begin(), sols.end()), sols.end());

        std::cout << "gcd(" << a << "," << m << ") = " << g << "\n";
        std::cout << "基础解（最小非负代表）: x0 = " << x0 << " (mod " << m1 << ")\n";
        std::cout << "所有解（取模 " << m_abs << " 的非负代表）共有 " << sols.size() << " 个：\n";
        for (size_t i = 0; i < sols.size(); ++i)
        {
            std::cout << sols[i] << (i + 1 == sols.size() ? "\n" : " ");
        }
        return 0;
    }

    std::cerr << "未知模式：" << mode << "。仅支持 1 或 2。\n";
    return 1;
}