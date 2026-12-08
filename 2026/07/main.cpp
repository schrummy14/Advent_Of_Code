#include "../../helpers/extras.hh"
#include <cmath>

std::unordered_map<std::string, std::string> locations;

std::string findLocation(std::string point)
{
    std::vector<std::string> instructions = splitString(locations[point], " ");
    if (instructions[0] == "at") {
        return instructions[1];
    } else if (instructions[0] == "between") {
        std::string L1 = findLocation(instructions[1]);
        std::string L2 = findLocation(instructions[3]);
        std::vector<std::string> p1_str = splitString(L1, ",");
        std::vector<std::string> p2_str = splitString(L2, ",");
        int p1x = std::stoi(p1_str[0]);
        int p1y = std::stoi(p1_str[1]);
        int p2x = std::stoi(p2_str[0]);
        int p2y = std::stoi(p2_str[1]);
        int p3x = (p1x + p2x) / 2;
        int p3y = (p1y + p2y) / 2;
        locations[point] = "at " + std::to_string(p3x) + "," + std::to_string(p3y);
        return findLocation(point);
    } else if (instructions[1] == "from") {
        std::vector<std::string> d_str = splitString(instructions[0], ",");
        int dx = std::stoi(d_str[0]);
        int dy = std::stoi(d_str[1]);
        std::vector<std::string> p_str = splitString(findLocation(instructions[2]), ",");
        int px = std::stoi(p_str[0]);
        int py = std::stoi(p_str[1]);
        int nx = px + dx;
        int ny = py + dy;
        locations[point] = "at " + std::to_string(nx) + "," + std::to_string(ny);
        return findLocation(point);
    }

    printf("Womp Womp...\n");
    std::exit(1);
}

void doPart1(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    while (getline(file, line)) {
        stripString(line);
        if (line.empty()) continue;
        std::vector<std::string> point_instruction = splitString(line, " is ");
        stripString(point_instruction[0]);
        stripString(point_instruction[1]);
        locations[point_instruction[0]] = point_instruction[1];
    }
    file.close();
    std::string location = findLocation("SHOVEL");
    printf("Part 1: %s\n", location.c_str());
}

// Part 2 is a linear system.
// Every instruction is an equation.
// Every location a variable.
enum class EquationType { At, From, Between };

struct Equation {
    EquationType type;
    std::string lhs;
    std::string a;
    std::string b;
    long long x = 0;
    long long y = 0;
};

std::vector<std::string> equationNames(const Equation& eq)
{
    if (eq.type == EquationType::At) return {eq.lhs};
    if (eq.type == EquationType::From) return {eq.lhs, eq.a};
    return {eq.lhs, eq.a, eq.b};
}

std::vector<Equation> loadEquations(const char* filename)
{
    std::ifstream file(filename);
    std::string line;
    std::vector<Equation> equations;

    // Build the equations
    while (getline(file, line)) {
        stripString(line);
        if (line.empty()) continue;

        std::vector<std::string> lhs_rhs = splitString(line, " is ");
        std::string lhs = lhs_rhs[0];
        std::string rhs = lhs_rhs[1];
        stripString(lhs);
        stripString(rhs);

        Equation eq;
        std::vector<std::string> parts = splitString(rhs, " ");
        eq.lhs = lhs;
        if (parts[0] == "at") {
            eq.type = EquationType::At;
            std::vector<std::string> coords = splitString(parts[1], ",");
            eq.x = std::stoll(coords[0]);
            eq.y = std::stoll(coords[1]);
        } else if (parts[0] == "between") {
            eq.type = EquationType::Between;
            eq.a = parts[1];
            eq.b = parts[3];
        } else {
            eq.type = EquationType::From;
            std::vector<std::string> offset = splitString(parts[0], ",");
            eq.x = std::stoll(offset[0]);
            eq.y = std::stoll(offset[1]);
            eq.a = parts[2];
        }
        equations.push_back(eq);
    }
    file.close();
    return equations;
}

bool solveForX(const std::vector<Equation>& equations, double& answerX, double& answerY, const std::string& X)
{
    std::unordered_map<std::string, std::vector<int>> varToEquations;
    for (int i = 0; i < static_cast<int>(equations.size()); ++i) {
        for (const std::string& name : equationNames(equations[i])) {
            varToEquations[name].push_back(i);
        }
    }

    if (varToEquations.count(X) == 0) {
        printf("%s is not mentioned in the input\n", X.c_str());
        return false;
    }

    // Find the connected component of equations/variables containing X.
    std::unordered_set<std::string> seenVars;
    std::queue<std::string> pendingVars;
    std::vector<char> seenEquation(equations.size(), 0);
    std::vector<int> componentEquations;

    seenVars.insert(X);
    pendingVars.push(X);

    while (!pendingVars.empty()) {
        std::string name = pendingVars.front();
        pendingVars.pop();

        for (int ei : varToEquations[name]) {
            if (seenEquation[ei]) continue;
            seenEquation[ei] = 1;
            componentEquations.push_back(ei);

            for (const std::string& next : equationNames(equations[ei])) {
                if (seenVars.insert(next).second) {
                    pendingVars.push(next);
                }
            }
        }
    }

    std::vector<std::string> names(seenVars.begin(), seenVars.end());
    std::sort(names.begin(), names.end()); // X will be the last row...

    std::unordered_map<std::string, int> index;
    for (int i = 0; i < static_cast<int>(names.size()); ++i) {
        index[names[i]] = i;
    }

    const int n = static_cast<int>(names.size());
    const int m = static_cast<int>(componentEquations.size());

    // Augmented matrix (n+2 by m)
    // n variables, then RHS for x and RHS for y
    // m equations
    // There will be null spaces but pray X doesn't have it
    // (or treat free variables as zero...)
    std::vector<std::vector<double>> matrix(
        m, std::vector<double>(n + 2, 0.0));

    for (int r = 0; r < m; ++r) {
        const Equation& eq = equations[componentEquations[r]];
        const int lhs = index[eq.lhs];
        matrix[r][lhs] = 1.0;

        if (eq.type == EquationType::At) {
            // X = nx,ny
            matrix[r][n] = static_cast<double>(eq.x);
            matrix[r][n + 1] = static_cast<double>(eq.y);
        } else if (eq.type == EquationType::From) {
            // X = A + nx,ny
            // X - A = nx,ny
            matrix[r][index[eq.a]] -= 1.0;
            matrix[r][n] = static_cast<double>(eq.x);
            matrix[r][n + 1] = static_cast<double>(eq.y);
        } else {
            // X = 0.5 * (A + B)
            // X - 0.5*A - 0.5*B = 0,0
            matrix[r][index[eq.a]] -= 0.5;
            matrix[r][index[eq.b]] -= 0.5;
        }
    }

    // Gauss-Jordan elimination with partial pivoting. The last two columns are
    // the right-hand sides for the x and y coordinates.
    const double eps = 1e-9;
    std::vector<int> pivotRow(n, -1);
    int row = 0;

    for (int col = 0; col < n && row < m; ++col) {
        int best = row;
        double bestValue = std::fabs(matrix[row][col]);

        for (int r = row + 1; r < m; ++r) {
            double value = std::fabs(matrix[r][col]);
            if (value > bestValue) {
                bestValue = value;
                best = r;
            }
        }

        if (bestValue < eps) continue; // its a zero, continue...

        std::swap(matrix[row], matrix[best]);

        const double pivot = matrix[row][col];
        for (int c = col; c < n + 2; ++c) {
            matrix[row][c] /= pivot;
        }

        for (int r = 0; r < m; ++r) {
            if (r == row) continue;
            const double factor = matrix[r][col];
            if (std::fabs(factor) < eps) continue;
            for (int c = col; c < n + 2; ++c) {
                matrix[r][c] -= factor * matrix[row][c];
            }
        }

        pivotRow[col] = row;
        ++row;
    }

    // // Plot everything....
    // for (int k = 0; k < m; k++) {
    //     printf("%d, %0.0f, %0.0f\n", k, matrix[k][n], matrix[k][n+1]);
    // }

    const int xIndex = index[X];
    const int xRow = pivotRow[xIndex];

    answerX = matrix[xRow][n];
    answerY = matrix[xRow][n + 1];
    return true;
}

void doPart2(const char* filename)
{
    std::vector<Equation> equations = loadEquations(filename);

    double x = 0.0;
    double y = 0.0;
    if (!solveForX(equations, x, y, "X")) {
        printf("Womp Womp...\n");
        return;
    }

    printf("Part 2: %0.0f,%0.0f\n", x, y);
}

int main(int narg, char* args[])
{
    std::string filename = "input.dat";
    if (narg > 1) filename = std::string(args[1]);
    doPart1(filename.c_str());
    doPart2(filename.c_str());
    return 0;
}
