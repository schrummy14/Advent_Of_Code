
#include "../../helpers/extras.hh"
#include <bits/stdc++.h>

std::unordered_map<int, std::unordered_set<int>> buildAdj(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    std::unordered_map<int, std::unordered_set<int>> adj;
    while (getline(file, line)) {
        stripString(line);
        std::vector<std::string> a_dash_b = splitString(line, "-");
        std::vector<std::string> b_comma_b = splitString(a_dash_b[1], ",");

        int a = std::stoi(a_dash_b[0]);
        adj[a];  // make sure the light exists even if it has no listed wire

        for (auto& b_str : b_comma_b) {
            stripString(b_str);
            int b = std::stoi(b_str);
            adj[a].insert(b);
            adj[b].insert(a);
        }
    }
    file.close();
    return adj;
}

void doPart1(const char* filename)
{
    // Build Adj
    auto adj = buildAdj(filename);

    // A light on the border of an n x n grid has degree 2 (corner) or 3 (edge)
    // while an interior light has degree 4.
    // BFS from the border gives every light its distance to the nearest
    // border. The square grid will have exactly one
    // light at maximum distance (middle light).
    std::unordered_map<int, int> dist;
    std::queue<int> q;

    for (const auto &[v, nbrs] : adj) {
        if (nbrs.size() < 4) {
            dist[v] = 0;
            q.push(v);
        }
    }

    int answer = -1;
    int bestDist = -1;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        int d = dist[v];
        if (d > bestDist) {
            bestDist = d;
            answer = v;
        }

        for (int u : adj[v]) {
            if (!dist.count(u)) {
                dist[u] = d + 1;
                q.push(u);
            }
        }
    }

    printf("Part 1: %d\n", answer);
}

struct Point {
    int x, y;
};

Point transform(Point p, int rotations, bool flip)
{
    if (flip) p.x = -p.x;
    for (int i = 0; i < rotations; ++i) {
        p = {-p.y, p.x};  // rotate 90 degrees
    }
    return p;
};

void doPart2(const char* filename)
{
    // Build Adj
    auto adj = buildAdj(filename);

    // From Part Two prompt.
    Point target1{47, 30};
    Point target2{29, 59};
    Point target3{56, 35};
    int wantedId = 2026;

    // Find the first corner (degree 2).
    int corner = -1;
    for (const auto& [id, neighbours] : adj) {
        if (neighbours.size() == 2) {
            corner = id;
            break;
        }
    }

    // Now walk the border until we find the next corner.
    // This gives the first row of the grid.
    std::vector<int> firstRow;
    firstRow.push_back(corner);
    while (true) {
        int cur = firstRow.back();

        // We reached the next corner.
        if (firstRow.size() > 1 && adj[cur].size() == 2) break;

        int prev = firstRow.size() >= 2 ? firstRow[firstRow.size() - 2] : -1;
        int nxt = -1;
        for (int u : adj[cur]) {
            if (u != prev && adj[u].size() < 4) {
                nxt = u;
                break;
            }
        }
        if (nxt == -1) break;
        firstRow.push_back(nxt);
    }

    // Assemble the entire grid now.
    int n = (int)firstRow.size();
    std::vector<std::vector<int>> grid;
    grid.push_back(firstRow);

    // Each cell in the next row is the unique neighbour of the cell above it
    // that is not already in the current row or the previous row.
    while ((int)grid.size() < n) {
        const std::vector<int>& cur = grid.back();

        std::unordered_set<int> seen;
        seen.reserve(2 * n);
        for (int v : cur) seen.insert(v);
        if (grid.size() >= 2) {
            for (int v : grid[grid.size() - 2]) seen.insert(v);
        }

        std::vector<int> nextRow;
        nextRow.reserve(n);

        for (int v : cur) {
            int candidate = -1;
            int count = 0;
            for (int u : adj[v]) {
                if (!seen.count(u)) {
                    candidate = u;
                    ++count;
                }
            }
            if (count == 1) nextRow.push_back(candidate);
        }
        grid.push_back(nextRow);
    }

    // Build the positions
    std::unordered_map<int, Point> position;
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            position[grid[y][x]] = {x, y};
        }
    }

    // Just try all 8 rotations/reflections...
    // For each one, translate so that light 1 lands on its target, then check
    // lights 2 and 3.
    for (int rotations = 0; rotations < 4; ++rotations) {
        for (int flip = 0; flip < 2; ++flip) {
            Point p1 = transform(position[1], rotations, flip);
            Point p2 = transform(position[2], rotations, flip);
            Point p3 = transform(position[3], rotations, flip);

            Point shift{target1.x - p1.x, target1.y - p1.y};

            if (p2.x + shift.x == target2.x &&
                p2.y + shift.y == target2.y &&
                p3.x + shift.x == target3.x &&
                p3.y + shift.y == target3.y) {
                Point answer = transform(position[wantedId], rotations, flip);
                answer.x += shift.x;
                answer.y += shift.y;

                printf("Part 2: %d,%d\n", answer.x, answer.y);
                return;
            }
        }
    }

    printf("Womp Womp...\n");
}

int main(int narg, char* args[])
{
    std::string filename = "/home/mschramm/Programs/AdventOfCode/2026/06/input.dat";
    if (narg > 1) filename = std::string(args[1]);
    doPart1(filename.c_str());
    doPart2(filename.c_str());
    return 0;
}
