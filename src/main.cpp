#include <exception>
#include <iostream>
#include "BST.h"
#include "reader.h"
#include <string>
#include <ctime>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <search_number>\n";
        return -1;
    }

    std::srand(time(NULL));

    int search_value = std::atoi(argv[2]);
    unsigned int comps = 0;
    try
    {
        BST tree;
        readFromFile(tree, argv[1]);
        bool result = tree.find(search_value, comps);
        std::cout << "Result of search " << search_value << " : " << (result ? "Found" : "Not found") << std::endl;
        std::cout << "Number of comparisons: " << comps << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}