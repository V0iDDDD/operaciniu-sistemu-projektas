#include <random>
#include <algorithm>
#include "program_loader.hpp"
#include "virtual_machine.hpp"

constexpr size_t VALUE_START = 5;

static std::string blockToString(const Block &block) {
    std::string str;
    for (int i = 0; i < BLOCK_WORDS; ++i) {
        for (int j = 0; j < WORD_SIZE; ++j) {
            char c = block.at(i).at(j);
            if (c == '\0') {
                return str;
            }
            str += c;
        }
    }

    return str;
}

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

static std::string addLineNum(const std::string &msg, size_t i) {
    return "Line " + std::to_string(i + 1) + ": " + msg;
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
            errorMsg = addLineNum("only empty lines and #comments can be written before $COD", i);
            return false;
        }

        if (line.length() < WORD_SIZE) {
            errorMsg = addLineNum("program line has to be empty or at least " + std::to_string(WORD_SIZE) + " characters long", i);
            return false;
        }

        if (line.size() > WORD_SIZE && segment != Segment::DATA) {
            if (!isComment(line, WORD_SIZE)) {
                errorMsg = addLineNum("only a #comment can follow a command or segment specifier", i);
                return false;
            }
        }

        if (word == "$COD") {
            if (segment != Segment::NONE) {
                errorMsg = addLineNum("attempt to enter code segment for the second time", i);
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
                errorMsg = addLineNum("unknown command", i);
                return false;
            }

            if (error == PI_ADDRESS) {
                errorMsg = addLineNum("invalid address, must be hex", i);
                return false;
            }

            if (commandNum >= VIRTUAL_BLOCKS * BLOCK_WORDS) {
                errorMsg = "Program too long, max " + std::to_string(VIRTUAL_BLOCKS * BLOCK_WORDS) + " commands";
                return false;
            }

            mem.writeWord(SUPER_FIRST_BLOCK * BLOCK_WORDS + commandNum, word);
            ++commandNum;
        }

        else if (segment == Segment::DATA) {
            uint16_t dataAddress;
            if (!fromHex("00" + word.substr(0, WORD_SIZE / 2), dataAddress)) {
                errorMsg = addLineNum("invalid address, must be hex", i);
                return false;
            }

            if (dataAddress < commandNum) {
                errorMsg = addLineNum("data overwrites code", i);
                return false;
            }

            if (line.substr(WORD_SIZE / 2, 3) != " : ") {
                errorMsg = addLineNum("invalid syntax; must be XY : [\"<your message>\"][<4 digit hex number>], X, Y - hex digits, [...] mark options", i);
                return false;
            }

            if (line.length() < VALUE_START + 1) {
                errorMsg = addLineNum("no data provided", i);
                return false;
            }

            if (line.at(VALUE_START) == '"') {
                size_t endOfMsg = line.find('"', VALUE_START + 1);

                if (endOfMsg == std::string::npos) {
                    errorMsg = addLineNum("missing end quote", i);
                    return false;
                }

                if (line.length() > endOfMsg + 1 && !isComment(line, endOfMsg + 1)) {
                    errorMsg = addLineNum("only a #comment can follow \"<your message>\"", i);
                    return false;
                }

                std::string msg = line.substr(VALUE_START + 1, endOfMsg - (VALUE_START + 1));

                if (msg.length() == 0) {
                    continue;
                }

                while (msg.length() % WORD_SIZE != 0) {
                    msg.append(" ");
                }

                int numberOfDataBlocks = msg.length() / WORD_SIZE;
                if (dataAddress + numberOfDataBlocks > VIRTUAL_BLOCKS * BLOCK_WORDS) {
                    errorMsg = addLineNum("message doesn't fit in the memory", i);
                    return false;
                }

                for (int k = 0; k < numberOfDataBlocks; ++k) {
                    mem.writeWord(SUPER_FIRST_BLOCK * BLOCK_WORDS + dataAddress + k, msg.substr(k * WORD_SIZE, WORD_SIZE));
                }
                
            }

            else {
                uint16_t hex;

                if (line.length() < VALUE_START + WORD_SIZE) {
                    errorMsg = addLineNum("invalid data (number must be 4 digit hex)", i);
                    return false;
                }

                if (line.length() > VALUE_START + WORD_SIZE && !isComment(line, VALUE_START + WORD_SIZE)) {
                    errorMsg = addLineNum("only a #comment can follow a hex number (data)", i);
                    return false;
                }

                if (!fromHex(line.substr(VALUE_START, WORD_SIZE), hex)) {
                    errorMsg = addLineNum("invalid data (number must be 4 digit hex)", i);
                    return false;
                }

                mem.writeWord(SUPER_FIRST_BLOCK * BLOCK_WORDS + dataAddress, line.substr(VALUE_START, WORD_SIZE));

            }

        }
    }

    errorMsg = "Missing $END mark";
    return false;
}

bool loadProgram(Memory &mem, ChannelDevice &chadev, std::array<bool, USER_BLOCKS - SHARED_BLOCKS> &usedBlocks, Word &ptr) {
    std::vector<int> freeBlockNumbers;

    for (int i = 0; i < USER_BLOCKS - SHARED_BLOCKS; ++i) {
        if (!usedBlocks[i]) {
            freeBlockNumbers.push_back(i);
        }
    }

    if (freeBlockNumbers.size() < VIRTUAL_BLOCKS + 1) {
        return false;
    }

    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(freeBlockNumbers.begin(), freeBlockNumbers.end(), g);

    int tableBlock = freeBlockNumbers.at(VIRTUAL_BLOCKS);
    int pageBlockNum;

    chadev.ST = ST_DT_SUPERVISOR_MEMORY;
    chadev.DT = ST_DT_USER_MEMORY;

    for (int i = 0; i < VIRTUAL_BLOCKS; ++i) {
        pageBlockNum = freeBlockNumbers.at(i);
        // keliam komandas ir duomenis i laisvus naudotojo atminties blokus

        chadev.SB = i;
        chadev.DB = pageBlockNum;
        chadev.xchg();
        
        usedBlocks[pageBlockNum] = true;

        // pildom puslapiu lentele
        mem.writeWord(tableBlock * BLOCK_WORDS + i, toHex(pageBlockNum));
    }

    ptr = toHex(tableBlock);
    usedBlocks[tableBlock] = true;

    return true;
}

bool loadProgramFromDiskByName(Memory &mem, ChannelDevice &chadev, ExternalMemory &extmem, std::array<bool, USER_BLOCKS - SHARED_BLOCKS> &usedBlocks, const Word &programName, Word &ptr, std::string &errorMsg) {
    std::vector<std::string> programLines;
    int start = extmem.findFirstProgramBlock(programName);
    int numberOfBlocks = extmem.numberOfBlocks();

    if (start == -1) {
        errorMsg = "Program not found";
        return false;
    }

    chadev.ST = ST_DT_EXTERNAL_MEMORY;
    chadev.DT = ST_DT_SUPERVISOR_MEMORY;

    for (int i = start; i < numberOfBlocks; ++i) {
        chadev.SB = i;
        chadev.DB = 0;
        chadev.xchg();

        std::string bufferBlockStr = blockToString(mem.readBlock(SUPER_FIRST_BLOCK));
        if (bufferBlockStr.substr(0, WORD_SIZE) == "----") {
            break;
        }

        programLines.push_back(bufferBlockStr);
    }

    if(!parseProgram(mem, programLines, errorMsg)) {
        return false;
    }

    if(!loadProgram(mem, chadev, usedBlocks, ptr)) {
        errorMsg = "Not enough memory";
        return false;
    }

    return true;
}

