// 计算模逆元并打印扩展欧几里得步骤
#include <iostream>
#include <vector>
#include <tuple>
#include <cstdint>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long a, m;
    if (!(std::cin >> a >> m))
    {
        std::cerr << "用法: 输入两个整数 a m（求 a 在模 m 下的逆元）\n";
        return 1;
    }
    if (m <= 0)
    {
        std::cerr << "模 m 必须为正整数。\n";
        return 1;
    }

    // 规范化 a 到 [0, m-1]
    long long a0 = a % m;
    if (a0 < 0)
        a0 += m;

    // 扩展欧几里得（迭代法），并打印每一步
    // 初始： r0 = a0, r1 = m; s0 = 1, s1 = 0; t0 = 0, t1 = 1
    long long r0 = a0, r1 = m;
    long long s0 = 1, s1 = 0;
    long long t0 = 0, t1 = 1;

    std::cout << "步骤表 (q, r_prev, r, r_next, s_prev, s, s_next, t_prev, t, t_next)\n";
    while (r1 != 0)
    {
        long long q = r0 / r1;
        long long r2 = r0 - q * r1;
        long long s2 = s0 - q * s1;
        long long t2 = t0 - q * t1;

        // 打印当前步骤信息（显示商 q 和更新后的 r2,s2,t2）
        std::cout << q << " , "
                  << r0 << " , " << r1 << " , " << r2 << " , "
                  << s0 << " , " << s1 << " , " << s2 << " , "
                  << t0 << " , " << t1 << " , " << t2 << "\n";

        // 移动窗口
        r0 = r1;
        r1 = r2;
        s0 = s1;
        s1 = s2;
        t0 = t1;
        t1 = t2;
    }

    long long gcd = r0;
    long long x = s0; // 满足 a0*x + m*y = gcd
    long long y = t0;

    std::cout << "最终: gcd = " << gcd << ", x = " << x << ", y = " << y << "\n";

    if (gcd != 1)
    {
        std::cout << "逆元不存在（gcd(a, m) != 1）。\n";
        return 0;
    }

    // 模逆元为 x mod m（确保为 [0,m-1] 范围）
    long long inv = x % m;
    if (inv < 0)
        inv += m;
    std::cout << "逆元: (" << a << ")^{-1} mod " << m << " = " << inv << "\n";
    return 0;
}