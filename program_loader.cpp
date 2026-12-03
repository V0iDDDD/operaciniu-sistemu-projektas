#include "program_loader.hpp"
#include "virtual_machine.hpp"

static bool isComment(const std::string &line, size_t start) {
    size_t j = 0;
    while (start + j < line.length()) {
        if (line[start + j] != '#' && line[start + j] != ' ') {
            return false;
        }
        else if (line[start + j] == '#') {
            return true;
        }
        
        ++j;
    }

    return false;
}

bool parseProgram(Memory &mem, const std::vector<std::string> &programLines, std::string &errorMsg) {

    enum class Segment {
        NONE, CODE, DATA
    };
    // isvalom supervezirone atminti
    for (int i = SUPER_FIRST_BLOCK; i < SUPER_FIRST_BLOCK + SUPER_BLOCKS; ++i) {
        for (int j = 0; j < BLOCK_WORDS; ++j) {
            mem.writeWord(i * BLOCK_WORDS + j, "");
        }
    }

    Segment segment = Segment::NONE;
    uint16_t commandNum = 0;
    size_t numberOfLines = programLines.size();

    for (size_t i = 0; i < numberOfLines; ++i) {
        std::string line = programLines.at(i);
        Word word = line.substr(0, WORD_SIZE);

        if (word == "") {
            continue;
        }

        if (isComment(line, 0)) {
            continue;
        }

        if (segment == Segment::NONE && word != "$COD") {
            errorMsg = "Line " + std::to_string(i + 1) + ": invalid syntax";
            return false;
        }

        if (line.length() < WORD_SIZE) {
            errorMsg = "Line " + std::to_string(i + 1) + ": invalid syntax";
            return false;
        }

        if (line.size() > WORD_SIZE && segment != Segment::DATA) {
            if (!isComment(line, WORD_SIZE)) {
                errorMsg = "Line " + std::to_string(i + 1) + ": invalid syntax";
                return false;
            }
        }

        if (word == "$COD") {
            if (segment != Segment::NONE) {
                errorMsg = "Line " + std::to_string(i + 1) + ": invalid syntax";
                return false;
            }
            segment = Segment::CODE;
            continue;
        }
        else if (word == "$DAT") {
            segment = Segment::DATA;
            continue;
        }

        else if (word == "$END") {
            return true;
        }

        if (segment == Segment::CODE) {
            uint8_t error = validateCommand(word);

            if (error == PI_OPCODE) {
                errorMsg = "Line " + std::to_string(i + 1) + ": unknown command";
                return false;
            }

            if (error == PI_ADDRESS) {
                errorMsg = "Line " + std::to_string(i + 1) + ": invalid address, must be hex";
                return false;
            }

            if (commandNum >= VIRTUAL_BLOCKS * BLOCK_WORDS) {
                errorMsg = "Program too long, max " + std::to_string(VIRTUAL_BLOCKS * BLOCK_WORDS) + " commands";
                return false;
            }

            mem.writeWord(SUPER_FIRST_BLOCK * BLOCK_WORDS + commandNum, word);
            ++commandNum;
        }
    }

    errorMsg = "Missing $END mark";
    return false;
}