#ifndef READER_H
#define READER_H

#include "BST.h"

#include <vector>
#include <string>

void shuffle(std::vector<int>& vec);
void readFromFile(BST& tree, const std::string& filename);

#endif
