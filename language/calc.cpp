#include <emscripten/emscripten.h>

exturn "C" {
    EMSCRIPTEN_KEEPALIVE
    std::map<char, std::map<char, int>> dict = {};
    string analyze(string passage) {
        passage.push_back('#')
        for (int i = 0, i < passage.size() -1, i++) {
            char cur_char = passage[i];
            char next_char = passage[i+1];
            if (next_char == '#') {
                static std::string result;
                result = 
            }
            dict[cur_char][next_char] ++;
        };
    }
}