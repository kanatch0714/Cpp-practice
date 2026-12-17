#include <emscripten/emscripten.h>
#include <string>
#include <map>
#include <random>
#include <vector>
#include <iterator>
#include <iostream>

using namespace std;

extern "C" {
    //TODO: n階マルコフ連鎖を実装。(尺取法)
    map<char, map<char, int>> dict = {};

    EMSCRIPTEN_KEEPALIVE
    const char* analyze(const char* input) {
        dict.clear();
        string passage(input);
        passage.push_back('#');

        //分析
        for (int i = 0; i + 1 < passage.size(); i++) {
            char cur_char = passage[i];
            char next_char = passage[i + 1];
            dict[cur_char][next_char]++;
        }

        //生成
        static string result_passage = "";
        result_passage.clear();

        //最初の一文字を決定
        random_device rd;
        mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, dict.size() - 1);
        int r = dist(gen);
        auto it = next(dict.begin(), r);
        char first_key = it->first;
        char first_char = first_key;
        result_passage.push_back(first_char);

        //マルコフ連鎖
        //50は暫定の文字数
        char key = first_key;
        
        
        vector<int> weights(0);

        while (true) {
            auto& val = dict[key];
            for (auto x : val) {
                int x_val = x.second;
                weights.push_back(x_val);
            }
            discrete_distribution<std::size_t> dist(weights.begin(), weights.end());
            int idx = dist(gen);
            char result = next(val.begin(), idx)->first;
            if (result =='#') {
                for (const auto& [cur_char, inner_map] : dict) {
                    cout << cur_char << ": { ";
                    for (const auto& [next_char, count] : inner_map) {
                        cout << next_char << ":" << count << " ";
                    }
                    cout << "}\n";
                return result_passage.c_str();
                }
            }
            result_passage.push_back(result);
            key = result;
            weights.clear();
        }

    }
}