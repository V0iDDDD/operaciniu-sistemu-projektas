#include "program_loader.hpp"
#include <iostream>

int failed = 0;

void check(bool condition, const std::string &name) {
    if (!condition) {
        std::cout << "KLAIDA: " << name << '\n';
        ++failed;
    }
}

// supervizorines atminties zodis (= programos virtualus adresas)
Word superWord(Memory &mem, int address) {
    return mem.readWord(SUPER_FIRST_BLOCK * BLOCK_WORDS + address);
}

const Word EMPTY(WORD_SIZE, '\0');

int main() {
    Memory mem;
    std::string err;

    // TEISINGOS PROGRAMOS

    check(parseProgram(mem, {"$COD", "LA10", "HALT", "$END"}, err)
          && superWord(mem, 0) == "LA10" && superWord(mem, 1) == "HALT",
          "paprasta programa");

    check(parseProgram(mem, {"$COD", "PMC0 # atspausdina", "HALT", "$END"}, err)
          && superWord(mem, 0) == "PMC0",
          "komentaras po komandos");

    check(parseProgram(mem, {"$COD", "# suma", "", "HALT", "$END"}, err)
          && superWord(mem, 0) == "HALT",
          "komentaro ir tuscia eilute praleidziamos");

    check(parseProgram(mem, {"$COD # kodas", "HALT", "$END # galas", ""}, err),
          "komentarai prie zymiu, tuscia eilute po $END");

    // senos programos likuciai turi isnykti
    parseProgram(mem, {"$COD", "ADDA", "SUBA", "MULA", "$END"}, err);
    check(parseProgram(mem, {"$COD", "HALT", "$END"}, err)
          && superWord(mem, 1) == EMPTY && superWord(mem, 2) == EMPTY,
          "supervizorine isvaloma pries skaitant");

    std::vector<std::string> full = {"$COD"};
    for (int i = 0; i < VIRTUAL_BLOCKS * BLOCK_WORDS; ++i) {
        full.push_back("ADDA");
    }
    full.push_back("$END");
    check(parseProgram(mem, full, err), "lygiai 256 komandos telpa");

    // KLAIDINGOS PROGRAMOS

    check(!parseProgram(mem, {"$COD", "HALT"}, err) && err == "Missing $END mark",
          "nera $END");

    check(!parseProgram(mem, {"$COD", "HALT", "# pabaiga"}, err) && err == "Missing $END mark",
          "nera $END, gale komentaras");

    check(!parseProgram(mem, {}, err) && err == "Missing $END mark",
          "tuscias failas");

    check(!parseProgram(mem, {"HALT", "$COD", "HALT", "$END"}, err),
          "komanda pries $COD");

    check(!parseProgram(mem, {"$COD", "ADDAB", "$END"}, err),
          "ADDAB (simboliai po komandos)");

    check(!parseProgram(mem, {"$COD", "XYZW", "$END"}, err) && err == "Line 2: unknown command",
          "nezinoma komanda");

    check(!parseProgram(mem, {"$COD", "LAZZ", "$END"}, err) && err == "Line 2: invalid address, must be hex",
          "LAZZ (adresas ne hex)");

    full.insert(full.end() - 1, "ADDA");   // 257 komandos
    check(!parseProgram(mem, full, err), "257 komandos netelpa");

    std::cout << (failed == 0 ? "test_loader: visi testai praejo\n" : "test_loader: yra klaidu\n");
    return failed == 0 ? 0 : 1;
}
