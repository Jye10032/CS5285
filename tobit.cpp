// ...existing code...
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned long long n;
    if (!(std::cin >> n))
    {
        std::cerr << "请提供一个非负整数作为输入。\n";
        return 1;
    }

    if (n == 0)
    {
        std::cout << "0 = 0 = 0\u22C52^0 = (0)_2\n";
        return 0;
    }

    // 保存每一位，从低位到高位
    std::vector<int> bits;
    unsigned long long temp = n;
    while (temp > 0)
    {
        bits.push_back(static_cast<int>(temp & 1ULL));
        temp >>= 1;
    }
    int highest = static_cast<int>(bits.size()) - 1;

    // 分解为若干 2^k 之和（仅列出系数为1的项）
    bool first = true;
    std::cout << n << " = ";
    for (int i = highest; i >= 0; --i)
    {
        if (bits[i])
        {
            if (!first)
                std::cout << " + ";
            std::cout << (1ULL << i);
            first = false;
        }
    }
    std::cout << "\n";

    // 打印 1⋅2^k + 0⋅2^{k-1} ... 形式
    for (int i = highest; i >= 0; --i)
    {
        if (i != highest)
            std::cout << "+";
        std::cout << bits[i] << "\u22C5" << "2^" << i;
    }
    std::cout << "\n";

    // 打印二进制表示
    std::string bin;
    bin.reserve(bits.size());
    for (int i = highest; i >= 0; --i)
        bin.push_back(bits[i] ? '1' : '0');
    std::cout << "(" << bin << ")_2\n";

    return 0;
}