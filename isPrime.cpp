// 判断一个非负整数是否为素数（64-bit 安全的确定性 Miller–Rabin）
#include <iostream>
#include <cstdint>
#include <vector>

using u64 = unsigned long long;
using u128 = unsigned __int128;

static u64 modmul(u64 a, u64 b, u64 mod)
{
    return (u64)((u128)a * b % mod);
}
static u64 modpow(u64 a, u64 d, u64 mod)
{
    u64 r = 1;
    while (d)
    {
        if (d & 1)
            r = modmul(r, a, mod);
        a = modmul(a, a, mod);
        d >>= 1;
    }
    return r;
}

static bool miller_rabin(u64 n)
{
    if (n < 2)
        return false;
    for (u64 p : {2ull, 3ull, 5ull, 7ull, 11ull, 13ull, 17ull, 19ull, 23ull, 29ull, 31ull, 37ull})
    {
        if (n % p == 0)
            return n == p;
    }
    // write n-1 as d*2^s
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0)
    {
        d >>= 1;
        ++s;
    }

    // Deterministic bases for 64-bit integers
    const u64 bases[] = {2ull, 325ull, 9375ull, 28178ull, 450775ull, 9780504ull, 1795265022ull};
    for (u64 a : bases)
    {
        if (a % n == 0)
            continue;
        u64 x = modpow(a % n, d, n);
        if (x == 1 || x == n - 1)
            continue;
        bool composite = true;
        for (int r = 1; r < s; ++r)
        {
            x = modmul(x, x, n);
            if (x == n - 1)
            {
                composite = false;
                break;
            }
        }
        if (composite)
            return false;
    }
    return true;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    u64 n;
    if (!(std::cin >> n))
        return 1;
    if (miller_rabin(n))
        std::cout << n << " is prime\n";
    else
        std::cout << n << " is composite\n";
    return 0;
}