#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Stats {
    size_t lines = 0;
    size_t words = 0;
    size_t chars = 0;
    std::map<std::string, size_t> freq;
};

std::string normalizeWord(const std::string& raw) {
    std::string clean;
    for (unsigned char ch : raw) {
        if (std::isalnum(ch)) {
            clean.push_back(static_cast<char>(std::tolower(ch)));
        }
    }
    return clean;
}

Stats analyzeText(const std::string& text) {
    Stats stats;
    stats.chars = text.size();

    std::istringstream lineStream(text);
    std::string line;
    while (std::getline(lineStream, line)) {
        stats.lines++;
        std::istringstream wordStream(line);
        std::string token;
        while (wordStream >> token) {
            stats.words++;
            std::string norm = normalizeWord(token);
            if (!norm.empty()) {
                stats.freq[norm]++;
            }
        }
    }
    return stats;
}

void printStats(const Stats& stats) {
    std::cout << "Lines: " << stats.lines << "\n";
    std::cout << "Words: " << stats.words << "\n";
    std::cout << "Chars: " << stats.chars << "\n";

    std::vector<std::pair<std::string, size_t>> sorted(stats.freq.begin(), stats.freq.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    std::cout << "Top words:\n";
    size_t limit = std::min<size_t>(5, sorted.size());
    for (size_t i = 0; i < limit; ++i) {
        std::cout << "  " << (i + 1) << ". " << sorted[i].first << " (" << sorted[i].second << ")\n";
    }
}

int main(int argc, char* argv[]) {
    std::string content;

    if (argc >= 2) {
        std::ifstream file(argv[1]);
        if (!file.is_open()) {
            std::cerr << "Error: cannot open file " << argv[1] << "\n";
            return 1;
        }
        std::ostringstream buf;
        buf << file.rdbuf();
        content = buf.str();
    } else {
        std::cout << "No file passed. Running built-in demo text...\n\n";
        content = "C++ fast systems code in C++.\n"
                  "Modern C++ uses standard containers and clean logic.\n"
                  "Portfolio code should stay clear and tested.";
    }

    Stats stats = analyzeText(content);
    printStats(stats);
    return 0;
}