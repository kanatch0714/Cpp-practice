#include <emscripten/emscripten.h>
#include <string>
#include <map>
#include <random>
#include <vector>
#include <iterator>

using namespace std;

extern "C" {
    map<char, map<char, int>> dict = {};

    EMSCRIPTEN_KEEPALIVE
    const string* analyze(const char* input) {
        string passage(input);
        passage.push_back('#');

        //分析
        for (int i = 0; i + 1 < passage.size(); i++) {
            char cur_char = passage[i];
            char next_char = passage[i + 1];
            dict[cur_char][next_char]++;
        }

        //生成
        string result_passage;
        //最初の一文字を決定
        random_device rd;
        std::uniform_int_distribution<int> dist(0, dict.size() - 1);
        int r = dist(gen);
        auto it = next(dict.begin(), r);
        char first_key = it->first;
        char first_char = first_key;
        result_passage.push_back(first_char);

        //マルコフ連鎖
        //50は暫定の文字数
        char key = first_key;
        
        mt19937 gen(rd());
        vector<int> weights(0);

        for (int i = 0; i < 50; i++) {
            auto& val = dict[key];
            for (auto x : val) {
                int x_val = x.second;
                weights.push_back(x_val);
            }
            discrete_distribution<std::size_t> dist(weights.begin(), weights.end());
            int idx = dist(gen);
            char result = next(val.begin(), idx)->first;
            if result 
            result_passage.push_back(result);
            key = result;
            weights.clear();
        }
    }
}