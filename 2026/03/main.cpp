
#include "../../helpers/extras.hh"

bool isValidSquare(size_t i, size_t j, size_t n, size_t size, std::vector<char>& GRID)
{
    return (GRID[i*n+j] == GRID[(i+size)*n+(j+size)]) &&
        (GRID[i*n+j] == GRID[(i+   0)*n+(j+size)]) &&
        (GRID[i*n+j] == GRID[(i+size)*n+(j+   0)]);
}

void doPart1(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    std::vector<char> GRID;
    size_t m = 0;
    size_t n = 0;
    while (getline(file, line)) {
        stripString(line);
        if (line.empty()) continue;
        m++;
        n = line.size();
        for (char c : line) {
            GRID.push_back(c == '#');
        }
    }
    file.close();
    size_t ans = 0;
    for (size_t i = 0; i < m; i++) {
        for (size_t j = 0; j < n; j++) {
            size_t maxSize = std::min(m-i, n-j);
            for (size_t size = 1; size <= maxSize; size++) {
                if (GRID[i*n+j] &&isValidSquare(i, j, n, size, GRID)) {
                    ans++;
                }
            }
        }
    }
    printf("Part 1: %zu\n", ans);
}

void doPart2(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    std::vector<char> GRID;
    int m = 0;
    int n = 0;
    std::set<std::array<int,2>> points;
    while (getline(file, line)) {
        stripString(line);
        if (line.empty()) continue;
        n = 0;
        for (char c : line) {
            if (c == '#') points.insert({m,n});
            n++;
        }
        m++;
    }
    file.close();
    assert(m == n);
    size_t ans = 0;
    // We are going point by point...
    for (auto p1 = points.begin(); p1 != points.end(); ++p1) {
        for (auto p2 = std::next(p1); p2 != points.end(); ++p2) {
            int ax = (*p1)[0];
            int ay = (*p1)[1];
            int bx = (*p2)[0];
            int by = (*p2)[1];

            int ddx = bx - ax;
            int ddy = by - ay;

            for (int sgn : {-1,1}) {
                int rx = -sgn*ddy;
                int ry = sgn*ddx;
                int cx = bx+rx;
                int cy = by+ry;
                int dx = ax+rx;
                int dy = ay+ry;

                // Check if these two points are ALSO in the set
                if (points.count({cx,cy}) && points.count({dx,dy})) ans++;
            }
        }
    }
    printf("Part 2: %zu\n", ans/4); // each square got counted 4 times (once per side)
}

int main(int narg, char* args[])
{
    std::string filename = "example.dat";
    if (narg > 1) filename = std::string(args[1]);
    doPart1(filename.c_str());
    doPart2(filename.c_str());
    return 0;
}
