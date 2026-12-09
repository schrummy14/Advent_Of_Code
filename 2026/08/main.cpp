
#include "../../helpers/extras.hh"
#include <cmath>

void doPart1(const char* filename)
{
    std::ifstream file(filename);
    std::string seed;
    getline(file, seed);
    seed = splitString(seed, ": ")[1];
    stripString(seed);
    std::string line;
    getline(file, line);
    line = splitString(line, ": ")[1];
    long long passwordStart = std::stoi(line);
    getline(file, line);
    line = splitString(line, ": ")[1];
    long long passwordLength = std::stoi(line);
    file.close();

    long long k = 0;
    while (true) {
        // expand password string
        std::string newBits = seed.substr(k,k+1);
        std::string stiBwen(newBits.rbegin(), newBits.rend());
        seed += stiBwen;
        k++;

        // printf("% lld: %s\n", k, seed.c_str());

        // check for password
        if (static_cast<long long>(seed.size()) > passwordLength + passwordStart + 1) {
            std::string password(seed.begin()+passwordStart-1, seed.begin()+passwordStart+passwordLength-1);
            printf("Part 1: %s\n", password.c_str());
            break;
        }
    }
}

// Follow a single character backwards until we get to it inside the seed
char password_at(const std::string& seed, long long p)
{
    const long long L0 = seed.length();
    if (p < L0) return seed[p];
    const long long x = p - L0; // how many generated characters come after the seed
    const long long n = (1 + std::sqrt(1 + 8*x)) / 2; // find the step that appended this position
    const long long prev = L0 + n*(n-1)/2; // length of the string before step n
    const long long j = p - prev; // offset of p inside the appended block
    p = 2*n - 2 -j; // map the appended position back to its index in the old string
    return password_at(seed, p);
}

void doPart2(const char* filename)
{
    std::ifstream file(filename);
    std::string seed;
    getline(file, seed);
    seed = splitString(seed, ": ")[1];
    stripString(seed);
    std::string line;
    getline(file, line);
    line = splitString(line, ": ")[1];
    long long passwordStart = std::stoll(line)+100000000000000; // fun...
    getline(file, line);
    line = splitString(line, ": ")[1];
    long long passwordLength = std::stoll(line);
    file.close();

    // Find the password, one character at a time...
    std::string password;
    for (long long k = 0; k < passwordLength; k++) {
        password += password_at(seed, passwordStart - 1 + k);
    }
    printf("Part 2: %s\n", password.c_str());
}

int main(int narg, char* args[])
{
    std::string filename = "example.dat";
    if (narg > 1) filename = std::string(args[1]);
    doPart1(filename.c_str());
    doPart2(filename.c_str());
    return 0;
}
