#include <emscripten/emscripten.h>
#include <string>
#include <map>

using namespace std;

extern "C" {
    map<char, map<char, int>> dict = {};

    EMSCRIPTEN_KEEPALIVE
    const char* analyze(const char* input) {
        string passage(input);
        passage.push_back('#');

        for (int i = 0; i + 1 < passage.size(); i++) {
            char cur_char = passage[i];
            char next_char = passage[i + 1];
            dict[cur_char][next_char]++;
        }

        static string result;
        result = "{";
        bool firstOuter = true;

        for (const auto& [k1, innerMap] : dict) {
            if (!firstOuter) result += ",";
            firstOuter = false;

            result += "\"" + string(1, k1) + "\":{";

            bool firstInner = true;
            for (const auto& [k2, count] : innerMap) {
                if (!firstInner) result += ",";
                firstInner = false;

                result += "\"" + string(1, k2) + "\":" + to_string(count);
            }
            result += "}";
        }
        result += "}";

        return result.c_str();
    }
}
