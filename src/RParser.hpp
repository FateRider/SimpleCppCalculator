#ifndef RPARSER_H
#define RPARSER_H

#include <string>
#include <vector>

class Rparser {
  public:
    bool RIsDigit(char ch) { return (ch >= '0' && ch <= '9'); }
    bool RIsAlpha(char ch) { return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'); }
    bool RIsMath(char ch) {
        std::string mathSymbols = "()+-*/^√%.!=";
        return mathSymbols.find(ch) != std::string::npos;
    }
    bool RIsUnknown(char ch) { return !RIsDigit(ch) && !RIsAlpha(ch) && !RIsMath(ch); }
    std::vector<std::string> parser(const std::string &input) {
        std::vector<std::string> output;

        std::string currentNumber;
        std::string currentAlpha;

        for (char ch : input) {
            if (RIsDigit(ch)) {
                if (!currentAlpha.empty()) {
                    output.push_back("CHAR: " + currentAlpha);
                    currentAlpha.clear();
                }
                currentNumber += ch;
            } else if (RIsAlpha(ch)) {
                if (!currentNumber.empty()) {
                    output.push_back("INT: " + currentNumber);
                    currentNumber.clear();
                }
                currentAlpha += ch;
            } else {
                if (!currentNumber.empty()) {
                    output.push_back("INT: " + currentNumber);
                    currentNumber.clear();
                }
                if (!currentAlpha.empty()) {
                    output.push_back("CHAR: " + currentAlpha);
                    currentAlpha.clear();
                }

                if (RIsMath(ch)) {
                    output.push_back(std::string("MATH: ") + ch);
                } else if (RIsUnknown(ch)) {
                    output.push_back(std::string("UNKNOWN: ") + ch);
                }
            }
        }

        if (!currentNumber.empty()) output.push_back("INT: " + currentNumber);
        if (!currentAlpha.empty()) output.push_back("CHAR: " + currentAlpha);

        return output;
    }
};

#endif // RPARSER_H