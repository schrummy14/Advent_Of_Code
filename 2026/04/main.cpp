#include "../../helpers/extras.hh"

// Return the length of the shortest instruction sequence whose repetition
// matches every known color in the barcode.
size_t minInstructions(const std::string& barcode)
{
    const size_t n = barcode.size();

    for (size_t period = 1; period <= n; period++) {
        std::vector<char> instruction(period, '\0');
        bool valid = true;

        for (size_t i = 0; i < n; i++) {
            if (barcode[i] == '?') continue; // '?' positions can be anything.
            char& slot = instruction[i % period];
            if (slot == '\0') {
                slot = barcode[i];
            } else if (slot != barcode[i]) {
                valid = false;
                break;
            }
        }
        if (valid) return period;
    }
    return n; // shouldn't get here...
}

void doPart1(const std::vector<std::string>& barcodes)
{
    size_t ans = 0;
    for (const std::string& barcode : barcodes) {
        ans += minInstructions(barcode);
    }
    std::cout << "Part 1: " << ans << "\n";
}

void doPart2(const std::vector<std::string>& barcodes)
{
    std::string giantBarcode;
    for (const std::string& barcode : barcodes) {
        giantBarcode += barcode;
    }
    std::cout << "Part 2: " << minInstructions(giantBarcode) << "\n";
}

int main(int argc, char* argv[])
{
    std::string filename = "input.dat";
    if (argc > 1) filename = argv[1];

    std::ifstream file(filename);
    std::string line;
    std::vector<std::string> barcodes;

    while (getline(file, line)) {
        stripString(line);
        if (!line.empty()) barcodes.push_back(line);
    }
    doPart1(barcodes);
    doPart2(barcodes);
    return 0;
}
