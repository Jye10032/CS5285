// ...existing code...
#include <iostream>
#include <cstdint>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned long long mod;
    // 约定：第一个输入为模 x，随后任意多个数，直到 EOF
    // 例子：
    // 交互输入：
    // 运行./ multiplying，输入： 1000 2 10 3 然后 Ctrl + D
    if (!(std::cin >> mod))
    {
        std::cerr << "请提供模 x 作为第一个输入。\n";
        return 1;
    }
    if (mod == 0)
    {
        std::cerr << "模 x 必须大于 0。\n";
        return 1;
    }

    unsigned long long result = 1 % mod;
    long long v;
    while (std::cin >> v)
    {
        long long vv = v % static_cast<long long>(mod);
        if (vv < 0)
            vv += mod;
        unsigned __int128 prod = static_cast<unsigned __int128>(result) * static_cast<unsigned __int128>(vv);
        result = static_cast<unsigned long long>(prod % mod);
    }

    std::cout << result << '\n';
    return 0;
}