
#include "../../helpers/extras.hh"
#include <unordered_map>
#include <algorithm>
#include <cassert>

std::unordered_map<std::string, int> getCounts(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    std::unordered_map<std::string, int> counts;
    while (getline(file, line)) {
        stripString(line);
        if (line.empty()) continue;
        counts[line]++;
    }
    file.close();
    return counts;
}

std::vector<std::pair<std::string, int>> sortCounts(const std::unordered_map<std::string, int>& counts)
{
    std::vector<std::pair<std::string, int>> entries(counts.begin(), counts.end());
    std::sort(entries.begin(), entries.end(),
          [](const auto& a, const auto& b) {
              if (a.second != b.second) return a.second > b.second;
              return a.first < b.first;   // alphabetical tie-break
          });
    return entries;
}

void doPart1(const std::vector<std::pair<std::string, int>>& entries)
{
    size_t ans = atoll(entries[0].first.c_str()) * atoll(entries[1].first.c_str()) * atoll(entries[2].first.c_str());
    std::cout << "Part 1: " << ans << "\n";
}

void doPart2(const std::vector<std::pair<std::string, int>>& entries)
{
    size_t ans2 = atoll(entries[entries.size() - 1].first.c_str()) * atoll(entries[entries.size() - 2].first.c_str()) * atoll(entries[entries.size() - 3].first.c_str());
    std::cout << "Part 2: " << ans2 << "\n";
}

int main(int narg, char* args[])
{
    std::string filename = "input.dat";
    if (narg > 1) filename = std::string(args[1]);
    auto counts = getCounts(filename.c_str());
    auto entries = sortCounts(counts);
    assert(entries.size() >= 3);
    doPart1(entries);
    doPart2(entries);
    return 0;
}
