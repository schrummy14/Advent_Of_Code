
#include "../../helpers/extras.hh"
#include <sstream>

std::set<std::string> part1_values;

std::string decToOct(const std::string& decimal)
{
    size_t value = std::stoull(decimal);

    std::ostringstream out;
    out << std::oct << value;
    return out.str();
}

std::string buttonPress(const std::string& curValue, const std::string& button)
{
    std::string newValue = curValue;
    if (button[0] == '*') {
        long long value = std::stoll(newValue);
        long long multiplier = std::stoll(button.substr(1));
        newValue = std::to_string(value * multiplier);
    } else if (button[0] == '/') {
        long long value = std::stoll(newValue);
        long long divider = std::stoll(button.substr(1));
        newValue = std::to_string(value / divider);
    } else if (button.size() == 4 && button[1] == '-' && button[2] == '>') { // a->b
        char a = button[0];
        char b = button[3];
        std::replace(newValue.begin(), newValue.end(), a, b);
    } else if (button == "oct") {
        newValue = decToOct(newValue);
    } else if (button == "bksp") {
        if (newValue.size() > 1) newValue.pop_back();
        else newValue = "0";
    } else {
        if (newValue == "0") newValue = button.substr(0);
        else newValue += button;
    }
    return newValue;
}

void threeDifferentLoops(const std::vector<std::string>& buttons)
{
    // Do all one button presses
    for (auto& button : buttons) {
        std::string curValue = "0";
        std::string newValue = buttonPress(curValue, button);
        part1_values.insert(newValue);
    }

    // Do all two button presses
    for (auto& b1 : buttons) {
        for (auto& b2 : buttons) {
            std::string curValue = "0";
            std::string newValue = buttonPress(curValue, b1);
            newValue = buttonPress(newValue, b2);
            part1_values.insert(newValue);
        }
    }

    // Do all three button presses
    for (auto& b1 : buttons) {
        for (auto& b2 : buttons) {
            for (auto& b3 : buttons) {
                std::string curValue = "0";
                std::string newValue = buttonPress(curValue, b1);
                newValue = buttonPress(newValue, b2);
                newValue = buttonPress(newValue, b3);
                part1_values.insert(newValue);
            }
        }
    }
}

void pressButtons(std::string value, int n, const std::vector<std::string>& buttons)
{
    if (n == 0) return;
    for (auto& button : buttons) {
        std::string newValue = buttonPress(value, button);
        part1_values.insert(newValue);
        pressButtons(newValue, n-1, buttons);
    }
}

void withRecursion(const std::vector<std::string>& buttons)
{
    std::string curValue = "0";
    pressButtons(curValue, 3, buttons);
}

void doPart1(const char* filename)
{
    std::ifstream file(filename);
    std::string line;

    getline(file, line);
    file.close();
    stripString(line);
    std::vector<std::string> buttons = splitString(line, " ");
    for (auto& button : buttons) {
        button.erase(button.begin());
        button.pop_back();
    }
    // threeDifferentLoops(buttons);
    withRecursion(buttons);
    size_t ans = 0;
    for (auto& val : part1_values) {
        ans += std::stoll(val);
    }
    printf("Part 1: %zu\n", ans);
}

std::set<std::string> part2_values;
void doButtonPresses(const std::string& curValue, const std::vector<std::string>& buttons)
{
    if (curValue.size() > 4 ) return;
    if (!part2_values.insert(curValue).second) return;
    for (auto& button : buttons) {
        std::string newValue = buttonPress(curValue, button);
       doButtonPresses(newValue, buttons);
    }
}

void doPart2(const char* filename)
{
    std::ifstream file(filename);
    std::string line;

    getline(file, line);
    file.close();
    stripString(line);
    std::vector<std::string> buttons = splitString(line, " ");
    for (auto& button : buttons) {
        button.erase(button.begin());
        button.pop_back();
    }
    std::string curValue = "0";
    doButtonPresses(curValue, buttons);
    size_t ans = 0;
    for (auto& val : part2_values) {
        ans += std::stoll(val);
    }
    printf("Part 2: %zu\n", ans);
}

int main(int narg, char* args[])
{
    std::string filename = "example.dat";
    if (narg > 1) filename = std::string(args[1]);
    doPart1(filename.c_str());
    doPart2(filename.c_str());
    return 0;
}
