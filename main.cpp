#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

struct Block {
    std::size_t start;
    std::size_t end;
    long double weight;
    long double weighted_sum;

    long double fitted() const { return weighted_sum / weight; }
};

int main(int argc, char* argv[]) {
    const bool decreasing = argc == 3 && std::string(argv[1]) == "--decreasing";
    if (!decreasing && argc != 2) {
        std::cerr << "Usage: monotone-response [--decreasing] measurements.tsv\n";
        return 2;
    }
    std::ifstream dataset(argv[argc - 1]);
    std::string line;
    if (!std::getline(dataset, line) || (line != "reading\tweight" && line != "reading\tweight\r")) {
        std::cerr << "Expected a reading and weight TSV header.\n";
        return 2;
    }

    std::vector<Block> blocks;
    std::vector<long double> readings;
    std::vector<long double> weights;
    while (std::getline(dataset, line)) {
        std::istringstream row(line);
        row.imbue(std::locale::classic());
        long double reading;
        long double weight;
        std::string extra;
        if (readings.size() >= 100000 || !(row >> reading) || row.get() != '\t' ||
            row.peek() == '\t' || !(row >> weight) || row >> extra ||
            !std::isfinite(reading) || std::abs(reading) > 1e60L || !std::isfinite(weight) ||
            weight < 1e-60L || weight > 1e60L) {
            std::cerr << "Invalid reading or weight at line " << readings.size() + 2 << ".\n";
            return 2;
        }
        readings.push_back(reading);
        weights.push_back(weight);
        const auto index = readings.size() - 1;
        blocks.push_back({index, index, weight, reading * weight});
        while (blocks.size() > 1) {
            const auto right = blocks.back();
            auto& left = blocks[blocks.size() - 2];
            if (decreasing ? left.fitted() > right.fitted() : left.fitted() < right.fitted()) {
                break;
            }
            left.end = right.end;
            left.weight += right.weight;
            left.weighted_sum += right.weighted_sum;
            blocks.pop_back();
        }
    }
    if (!dataset.eof() || readings.empty()) {
        std::cerr << "A readable file with at least one measurement is required.\n";
        return 2;
    }

    std::cout << std::setprecision(8) << ("Weighted ") << (decreasing ? "decreasing" : "monotone") << " fit | " << readings.size()
              << " readings | " << blocks.size() << " blocks\n"
              << "First\tLast\tWeight\tFit\n";
    long double error = 0;
    for (const auto& block : blocks) {
        const auto fitted = block.fitted();
        std::cout << block.start + 1 << '\t' << block.end + 1 << '\t' << block.weight
                  << '\t' << fitted << '\n';
        for (auto index = block.start; index <= block.end; ++index) {
            const auto difference = readings[index] - fitted;
            error += weights[index] * difference * difference;
        }
    }
    std::cout << "Weighted squared error: " << error << '\n';
}
