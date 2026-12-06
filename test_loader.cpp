#include "program_loader.hpp"
#include "paging.hpp"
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

      // $DAT DALIS -- TEISINGOS

      check(parseProgram(mem, {"$COD", "$END"}, err), "tuscia programa");

      check(parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : \"abc\"", "$END"}, err)
            && superWord(mem, 0xF0) == "abc ",
            "trumpas tekstas papildomas tarpais");

      check(parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : \"labas pasauli nnnn\" # ats", "$END"}, err)
            && superWord(mem, 0xF0) == "laba" && superWord(mem, 0xF1) == "s pa"
            && superWord(mem, 0xF3) == "i nn" && superWord(mem, 0xF4) == "nn  ",
            "tekstas per kelis zodzius, komentaras po kabutes");

      check(parseProgram(mem, {"$COD", "HALT", "$DAT", "FC : \"abcdefghijklmnop\"", "$END"}, err)
            && superWord(mem, 0xFF) == "mnop",
            "tekstas baigiasi tiksliai FF");

      check(parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : 0005", "F1 : FFFF # -1", "$END"}, err)
            && superWord(mem, 0xF0) == "0005" && superWord(mem, 0xF1) == "FFFF",
            "skaiciai");

      check(parseProgram(mem, {"$COD", "HALT", "$DAT", "01 : 0005", "$END"}, err)
            && superWord(mem, 0) == "HALT" && superWord(mem, 1) == "0005",
            "duomenys iskart po kodo");

      // $DAT DALIS -- KLAIDINGOS

      check(!parseProgram(mem, {"$DAT", "00 : \"Labas rytas\"", "$END"}, err), "nera kodo dalies");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "FC : \"abcdefghijklmnopq\"", "$END"}, err),
            "tekstas netelpa uz FF");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : \"abc", "$END"}, err)
            && err == "Line 4: missing end quote",
            "nera uzdaranciosios kabutes");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : \"abc\" x", "$END"}, err),
            "simboliai po kabutes");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : 05", "$END"}, err),
            "skaicius trumpesnis nei 4");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : 00GZ", "$END"}, err),
            "skaicius ne hex");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : 00051", "$END"}, err),
            "skaicius ilgesnis nei 4");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "G0 : 0005", "$END"}, err)
            && err == "Line 4: invalid address, must be hex",
            "duomenu adresas ne hex");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "00 : 0005", "$END"}, err)
            && err == "Line 4: data overwrites code",
            "duomenys ant kodo");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 = 0005", "$END"}, err),
            "blogas skirtukas");

      check(!parseProgram(mem, {"$COD", "HALT", "$DAT", "F0 : ", "$END"}, err),
            "nera reiksmes");

      // loadProgram

      {
            Memory m;
            ExternalMemory hdd;
            ChannelDevice ch(m, hdd);
            std::array<bool, SHARED_FIRST_BLOCK> used{};
            Word ptr;
            parseProgram(m, {"$COD", "LA10", "HALT", "$DAT", "F0 : \"abcd\"", "$END"}, err);

            int count = 0;
            bool ok = loadProgram(m, ch, used, ptr);
            for (bool b : used) {
                  count += b;
            }
            check(ok && count == VIRTUAL_BLOCKS + 1, "pazymeti 17 bloku");

            check(m.readWord(translate(m, ptr, 0)) == "LA10" && m.readWord(translate(m, ptr, 1)) == "HALT"
                  && m.readWord(translate(m, ptr, 0xF0)) == "abcd",
                  "per puslapiu lentele randamos komandos ir duomenys");

            Word ptr2, ptr3, ptr4, ptr5;
            check(loadProgram(m, ch, used, ptr2) && loadProgram(m, ch, used, ptr3) && loadProgram(m, ch, used, ptr4),
                  "telpa 4 programos");
            check(!loadProgram(m, ch, used, ptr5), "5-a programa netelpa");
            check(m.readWord(translate(m, ptr, 0)) == "LA10", "kitos programos nesugadina pirmosios");
      }

      { 
            Memory m;
            ExternalMemory hdd;
            ChannelDevice ch(m, hdd);
            std::array<bool, SHARED_FIRST_BLOCK> used{};
            for (int i = 0; i < SHARED_FIRST_BLOCK - VIRTUAL_BLOCKS; ++i) {
                  used[i] = true;   // laisvi tik 16 bloku
            }
            Word ptr;
            parseProgram(m, {"$COD", "HALT", "$END"}, err);
            bool ok = loadProgram(m, ch, used, ptr);
            int count = 0;
            for (bool b : used) {
                  count += b;
            }
            check(!ok && count == SHARED_FIRST_BLOCK - VIRTUAL_BLOCKS, "netelpant nieko nepazymima");
      }

    std::cout << (failed == 0 ? "test_loader: visi testai praejo\n" : "test_loader: yra klaidu\n");
    return failed == 0 ? 0 : 1;
}
