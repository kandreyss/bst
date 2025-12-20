#include "reader.h"

#include <iostream>
#include <stdexcept>
#include <vector>
#include <cstdlib>
#include <fstream>

void shuffle(std::vector<int>& vec) {
    size_t size = vec.size();

    if (size <= 1)
        throw std::invalid_argument("Not enough input numbers to shuffle (0 or 1).");

    for (size_t i = size - 1; i > 0; --i) {
        size_t j = std::rand() % (i + 1);

        std::swap(vec[i], vec[j]);
    }
}

void readFromFile(BST& tree, const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file)
        throw std::runtime_error("Failed to open file '" + filename + "' for reading.");

    std::vector<int> vec;
    int v;

    while (file >> v)
        vec.push_back(v);

    file.close();
    shuffle(vec);

    for (int el : vec)
        tree.insert(el);
}