// 把扩展欧几里得过程打印为“前向除法列”和“从后向前逐步代入”的形式
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>

using ll = long long;

static std::string replace_all(std::string s, const std::string &oldv, const std::string &newv)
{
    size_t pos = 0;
    while ((pos = s.find(oldv, pos)) != std::string::npos)
    {
        s.replace(pos, oldv.size(), newv);
        pos += newv.size();
    }
    return s;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ll a, b;
    if (!(std::cin >> a >> b))
    {
        std::cerr << "用法: 输入两个整数 a b\n";
        return 1;
    }

    // 为了按示例在除法列中把较大数放在前面，构造 r0 >= r1 的初始序列
    bool swapped = false;
    ll r0 = a, r1 = b;
    if (r1 > r0)
    {
        r0 = b;
        r1 = a;
        swapped = true;
    }

    std::vector<ll> r;
    std::vector<ll> q;
    r.push_back(r0);
    r.push_back(r1);

    // 欧几里得前向过程，记录 q 和 r
    while (true)
    {
        ll r_prev = r[r.size() - 2];
        ll r_cur = r[r.size() - 1];
        if (r_cur == 0)
            break;
        ll qi = r_prev / r_cur;
        ll rn = r_prev - qi * r_cur;
        q.push_back(qi);
        r.push_back(rn);
        if (rn == 0)
            break;
    }

    int k = static_cast<int>(r.size()) - 2; // r[k] 是最后非零余数（gcd），r[k+1]==0

    // 打印开头并给出原始 a,b 赋值
    std::cout << "Let a = " << a << " and b = " << b << ".\n\n";
    std::cout << "From the Euclidean algorithm,\n";
    // 打印前向除法列：形如 999 = 1 x 911 + 88
    for (int i = 0; i <= k - 1; ++i)
    {
        std::cout << " " << r[i] << " = " << q[i] << " x " << r[i + 1] << " + " << r[i + 2] << "\n";
    }
    std::cout << " => gcd(a, b) = " << r[k] << "\n\n";

    // 逐步从后向前代入，生成带占位符的表达式并逐步替换
    auto R = [&](int idx) -> std::string
    { return std::string("R") + std::to_string(idx); };
    // 初始： Rk = R(k-2) - q_{k-1} * R(k-1)
    std::string expr;
    if (k >= 1)
        expr = R(k) + " = " + R(k - 2) + " - " + std::to_string(q[k - 1]) + " x " + R(k - 1);
    else
        expr = R(0) + " = " + R(0); // 特殊情况：两个数相等或类似情况

    std::cout << "Tracing backward, we get\n";

    // 用数值渲染函数
    auto render_nums = [&](const std::string &s) -> std::string
    {
        std::string out = s;
        for (int j = 0; j <= k; ++j)
            out = replace_all(out, R(j), std::to_string(r[j]));
        return out;
    };

    // 打印初始后向等式（数值版）
    std::cout << render_nums(expr) << "\n";

    // 逐步替换 Rj（从 j=k-1 降到 2）
    for (int j = k - 1; j >= 2; --j)
    {
        std::string target = R(j);
        std::string replacement = "(" + R(j - 2) + " - " + std::to_string(q[j - 1]) + " x " + R(j - 1) + ")";
        expr = replace_all(expr, target, replacement);
        std::cout << render_nums(expr) << "\n";
    }

    // 最终 expr 应仅含 R0 和 R1，打印一个空行后给出线性组合系数
    std::cout << "\n";

    // 计算系数 s,t 使得 gcd = s*r0 + t*r1
    std::vector<ll> s(r.size(), 0), t(r.size(), 0);
    s[0] = 1;
    t[0] = 0;
    s[1] = 0;
    t[1] = 1;
    for (size_t i = 0; i + 2 <= static_cast<size_t>(k); ++i)
    {
        s[i + 2] = s[i] - q[i] * s[i + 1];
        t[i + 2] = t[i] - q[i] * t[i + 1];
    }
    ll sk = s[k];
    ll tk = t[k];

    std::cout << "Final linear combination:\n";
    std::cout << r[k] << " = " << sk << " x " << r0 << " + " << tk << " x " << r1 << "\n\n";

    // 把 r0,r1 对应回原始 a,b 并显示数值形式（便于理解）
    if (swapped)
    {
        // r0 == b, r1 == a
        std::cout << r[k] << " = " << sk << " x b + " << tk << " x a\n";
        std::cout << "Using numeric inputs (a=" << a << ", b=" << b << "):\n";
        std::cout << r[k] << " = " << sk << " x " << b << " + " << tk << " x " << a << "\n";
    }
    else
    {
        // r0 == a, r1 == b
        std::cout << r[k] << " = " << sk << " x a + " << tk << " x b\n";
        std::cout << "Using numeric inputs (a=" << a << ", b=" << b << "):\n";
        std::cout << r[k] << " = " << sk << " x " << a << " + " << tk << " x " << b << "\n";
    }

    return 0;
}