#include <fstream>
#include "external_memory.hpp"


Block ExternalMemory::readBlock(int blockNum) {
    Block block;
    std::string paddedLine = lines.at(blockNum);
    while (paddedLine.length() < BLOCK_WORDS * WORD_SIZE) {
        paddedLine += '\0';
    }

    for (int i = 0; i < BLOCK_WORDS; ++i) {
       block.at(i) = paddedLine.substr(i * WORD_SIZE, WORD_SIZE);
    }

    return block;
}

int ExternalMemory::findFirstProgramBlock(const Word &programName) {
    for (size_t i = 0; i + 2 < lines.size(); ++i) {
        if (lines.at(i).substr(0, WORD_SIZE) == "----" && lines.at(i + 1).substr(0, WORD_SIZE) == programName) {
            return i + 2;
        }
    }

    return -1;
}

bool ExternalMemory::load(const std::string &fileName, std::string &errorMsg) {
    std::ifstream file(fileName);

    std::string line;
    int lineNum = 0;

    lines.clear();

    if (file.is_open()) {
        while (getline(file, line)) {
            if (line.length() > BLOCK_WORDS * WORD_SIZE) {
                errorMsg = "Line " + std::to_string(lineNum + 1) + ": line is too long. Must be not longer than " + std::to_string(BLOCK_WORDS * WORD_SIZE) + " symbols";
                lines.clear();
                return false;
            }

            else {
                lines.push_back(line);
            }
            ++lineNum;
        }
    }

    else {
        errorMsg = "Unable to access external memory";
        return false;
    }

    this->fileName = fileName;
    return true;
}

std::string ExternalMemory::getFileName() {
    return fileName;
}
int ExternalMemory::numberOfBlocks() {
    return lines.size();
}