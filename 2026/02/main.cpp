
#include "../../helpers/extras.hh"

void doPart1(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    char wayPoints[] = {'r','o','y','g','b','v'};
    while (getline(file, line)) {
        size_t distance = 0;
        size_t currentPosition = 0;
        stripString(line);
        for (char c : line) {
            do {
                currentPosition = (currentPosition + 1) % 6;
                distance++;
            } while (wayPoints[currentPosition] != c);
        }
        std::cout << "Part 1: " << distance << "\n";
    }
    file.close();
}

void doPart2(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    while (getline(file, line)) {
        int wayPointCounts[] = {0, 0, 0, 0, 0, 0};
        size_t distance = 0;
        stripString(line);
        static constexpr std::string_view wayPoints = "roygbv";
        for (char c : line) {
            size_t pos = wayPoints.find(c);
            wayPointCounts[pos]++;
        }

        // First all the r, then v, then b, then g, then y, then o
        distance += wayPointCounts[0] * 6;
        int previousLocation = 0;
        for (int k = 5; k > 0; k--) {
            if (wayPointCounts[k] == 0) continue;
            distance += (wayPointCounts[k]-1) * 6;
            distance += (k-previousLocation+6) % 6;
            previousLocation = k;
        }
        std::cout << "Part 2: " << distance << "\n";
    }
    file.close();
}

int main(int narg, char* args[])
{
    std::string filename = "example.dat";
    if (narg > 1) filename = std::string(args[1]);
    doPart1(filename.c_str());
    doPart2(filename.c_str());
    return 0;
}
