#include <iostream>
#include <map>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>


std::vector<std::string> split(std::string line, char delim){
    std::vector<std::string> to_return;
    std::stringstream ss(line);
    std::string part_line;
    while (std::getline(ss, part_line, delim)){
        to_return.push_back(part_line);
    }
    return to_return;
}

template<typename T1, typename T2>
std::vector<T1> get_keys(std::map<T1, T2> data){
    std::vector<T1> keys;
    for (T1 key data){
        keys.push_back(key);
    }
    return keys;
}


class ASCIMatic{
    private:
    int _max_word;
    int _max_line;
    void eval_words_weights(){
        std::string line;
        std::ifstream data(root_input);
        while (std::getline(data, line)){
            for (std::string word:split(line, ' ')){
                if (words_weights.count(word) > 0){
                    words_weights[word] ++;
                }else{
                    words_weights[word] = 1;
                }
                if (words_weights[word]> _max_word){
                    _max_word = words_weights[word];
                }
            }
        }
    }
    void eval_line_weights(){
        std::string line;
        std::fstream data(root_input);
        while (std::getline(data, line)){
            int count;
            int bad_count;
            for (std::string word:split(line, ' ')){
                if (words_weights[word] == _max_word ||
                     words_weights[word] == _max_word - 1){
                        count += std::pow(0.5, bad_count);
                        bad_count = 0;
                        count += 1;
                }else{
                    bad_count ++;
                }
            } 
            if (_max_line < count){
                _max_line = count;
            }
            lines_weights[line] = count;
        }
    }
    void write_lines(int n){
        int count;
        std::ofstream writer(root_output);
        for (std::string line : get_keys(lines_weights)){
            if (lines_weights[line] == _max_line){
                if (count <= n){ 
                writer << line<< std::endl;
                count ++;
                };
            }
        }
    }
    public:
        std::map<std::string, int> words_weights;
        std::map<std::string, int> lines_weights;
        std::string root_input;
        std::string root_output;
        int transform(std::string root_input, std::string root_output, int n){
            eval_words_weights();
            eval_line_weights();
            write_lines(n);
            return 0;
        }
};

int main(){
    ASCIMatic MyClass;
    return     MyClass.transform("C:\\Users\\Alexandr\\C++Projects\\OOP\\input.txt",
        "C:\\Users\\Alexandr\\C++Projects\\OOP\\output.txt",
         3);
}