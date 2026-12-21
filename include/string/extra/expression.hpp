#pragma once
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

// LL(1) 表达式与语法树 · O(n)
// 把优先级拆成表达式、乘除项与基本项，向前看一个符号决定分支。节点按子表达式先于父表达式的顺序保存。
// 节点从 0 开始，支持括号、一元正负号和四则运算。语法错误或除零抛出异常，调用者需保证中间结果可表示。
namespace cp {
// 单符号前瞻，按加减、乘除、一元符号、括号的优先级构造语法树。节点从 0 编号。
// 解析十进制非负常数字面量。算术溢出由调用者按值域选择 T 处理。
template <class T = long long> class ExpressionTree {
  public:
    struct Node {
        char op;
        int left, right;
        T value;
    };
    std::vector<Node> nodes;
    int root = -1;

  private:
    std::string_view s;
    size_t pos = 0;
    char peek() {
        while (pos < s.size() && std::isspace((unsigned char)s[pos]))
            ++pos;
        return pos < s.size() ? s[pos] : 0;
    }
    [[noreturn]] void fail() const {
        throw std::invalid_argument("表达式错误，下标 " + std::to_string(pos));
    }
    int emit(char op, int l = -1, int r = -1, T v = {}) {
        nodes.push_back({op, l, r, v});
        return int(nodes.size()) - 1;
    }
    int atom() {
        char c = peek();
        if (c == '+' || c == '-') {
            ++pos;
            int x = atom();
            return c == '+' ? x : emit('~', x);
        }
        if (c == '(') {
            ++pos;
            int x = expr();
            if (peek() != ')')
                fail();
            ++pos;
            return x;
        }
        if (c < '0' || c > '9')
            fail();
        T v = 0;
        while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9')
            v = v * 10 + int(s[pos++] - '0');
        return emit('n', -1, -1, v);
    }
    int term() {
        int x = atom();
        while (peek() == '*' || peek() == '/') {
            char c = s[pos++];
            int y = atom();
            x = emit(c, x, y);
        }
        return x;
    }
    int expr() {
        int x = term();
        while (peek() == '+' || peek() == '-') {
            char c = s[pos++];
            int y = term();
            x = emit(c, x, y);
        }
        return x;
    }

  public:
    explicit ExpressionTree(std::string_view text) : s(text) {
        root = expr();
        peek();
        if (pos != s.size())
            fail();
        s = {};
    }
    T eval() const {
        std::vector<T> a;
        for (auto [op, l, r, v] : nodes) {
            if (op == 'n')
                a.push_back(v);
            else if (op == '~')
                a.push_back(-a[l]);
            else if (op == '+')
                a.push_back(a[l] + a[r]);
            else if (op == '-')
                a.push_back(a[l] - a[r]);
            else if (op == '*')
                a.push_back(a[l] * a[r]);
            else {
                if (a[r] == T{})
                    throw std::domain_error("除数为零");
                a.push_back(a[l] / a[r]);
            }
        }
        return a[root];
    }
};
} // namespace cp
