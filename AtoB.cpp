// filepath: /Users/user/vscode/CS5285/AtoB.cpp
// 根据给定的 n 个初始密码与 n 个对应密码，逐字符对输入行做替换并输出（直到 EOF）
// 支持单字符映射（若源为字母，同时为大/小写字符提供相应映射）
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>

static std::string
to_upper(const std::string &s)
{
    std::string r;
    r.reserve(s.size());
    for (unsigned char c : s)
        r.push_back(static_cast<char>(std::toupper(c)));
    return r;
}
static std::string to_lower(const std::string &s)
{
    std::string r;
    r.reserve(s.size());
    for (unsigned char c : s)
        r.push_back(static_cast<char>(std::tolower(c)));
    return r;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n))
    {
        std::cerr << "用法: 首先输入整数 n，随后读取 n 个初始密码，再读取 n 个对应的加密密码，最后从 stdin 读取查询直到 EOF。\n";
        return 1;
    }

    std::vector<std::string> src(n), dst(n);
    for (int i = 0; i < n; ++i)
    {
        if (!(std::cin >> src[i]))
        {
            std::cerr << "输入错误：读取初始密码失败。\n";
            return 1;
        }
    }
    for (int i = 0; i < n; ++i)
    {
        if (!(std::cin >> dst[i]))
        {
            std::cerr << "输入错误：读取对应加密密码失败。\n";
            return 1;
        }
    }

    // 构建字符映射（仅处理 src 长度为1 的情况）
    std::unordered_map<char, std::string> cmap;
    cmap.reserve(n * 2);
    for (int i = 0; i < n; ++i)
    {
        if (src[i].size() == 1)
        {
            char s0 = src[i][0];
            std::string d = dst[i];
            cmap[s0] = d;
            if (std::isalpha(static_cast<unsigned char>(s0)))
            {
                if (std::islower(static_cast<unsigned char>(s0)))
                {
                    cmap[static_cast<char>(std::toupper(s0))] = to_upper(d);
                }
                else
                {
                    cmap[static_cast<char>(std::tolower(s0))] = to_lower(d);
                }
            }
        }
    }

    // 吃掉当前行尾的换行，准备用 getline 读取后续带空格的整行查询
    std::string line;
    std::getline(std::cin, line);

    while (std::getline(std::cin, line))
    {
        std::string out;
        out.reserve(line.size() * 2);
        for (unsigned char uc : line)
        {
            char c = static_cast<char>(uc);
            auto it = cmap.find(c);
            if (it != cmap.end())
                out += it->second;
            else
                out.push_back(c);
        }
        std::cout << out << '\n';
    }

    return 0;
}