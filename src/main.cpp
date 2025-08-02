
#include "RParser.hpp"
#include <iostream>
#include <stack>

bool isNumber(const std::string &token) {
    if (token.empty()) return false;
    size_t start = (token[0] == '-' || token[0] == '+') ? 1 : 0;
    if (start == 1 && token.size() == 1) return false;

    for (size_t i = start; i < token.size(); ++i) {
        if (!std::isdigit(token[i])) return false;
    }
    return true;
}

int precedence(const std::string &op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/" || op == "%") return 2;
    if (op == "^") return 3;
    return 0;
}

std::vector<std::string> toPostfix(const std::vector<std::string> &tokens) {
    std::vector<std::string> output;
    std::stack<std::string> ops;

    for (const std::string &token : tokens) {
        if (isNumber(token)) {
            output.push_back(token);
        } else if (token == "(") {
            ops.push(token);
        } else if (token == ")") {
            while (!ops.empty() && ops.top() != "(") {
                output.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty()) ops.pop(); // '('
        } else {
            while (!ops.empty() && precedence(token) <= precedence(ops.top())) {
                output.push_back(ops.top());
                ops.pop();
            }
            ops.push(token);
        }
    }

    while (!ops.empty()) {
        output.push_back(ops.top());
        ops.pop();
    }

    return output;
}

int evaluatePostfix(const std::vector<std::string> &postfix) {
    std::stack<int> values;

    for (const std::string &token : postfix) {
        if (isNumber(token)) {
            values.push(std::stoi(token));
        } else {
            int b = values.top();
            values.pop();
            int a = values.top();
            values.pop();
            if (token == "+") values.push(a + b);
            else if (token == "-")
                values.push(a - b);
            else if (token == "*")
                values.push(a * b);
            else if (token == "/")
                values.push(a / b);
            else if (token == "%")
                values.push(a % b);
            else if (token == "^") {
                int result = 1;
                for (int i = 0; i < b; ++i)
                    result *= a;
                values.push(result);
            }
        }
    }

    return values.top();
}

std::vector<std::string> filterMathTokens(const std::vector<std::string> &tokens) {
    std::vector<std::string> mathTokens;

    for (const auto &token : tokens) {
        if (token.rfind("INT:", 0) == 0 || token.rfind("MATH:", 0) == 0) {
            std::string cleanToken = token.substr(token.find(' ') + 1);
            mathTokens.push_back(cleanToken);
        }
    }

    return mathTokens;
}

int main() {
    std::vector<std::string> result;
    std::string yourInput;
    std::cout << " Calculator : ";
    std::getline(std::cin, yourInput);
    std::cout << std::endl;

    Rparser parserObj;

    result = parserObj.parser(yourInput);
    auto mathTokens = filterMathTokens(result);
    auto postFix = toPostfix(mathTokens);

    std::cout << "\n Result : " << evaluatePostfix(postFix) << std::endl;

    return 0;
}