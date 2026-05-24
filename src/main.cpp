#include <iostream>
#include <cctype>
#include <string>
#include <vector>
#include <stdexcept>


std::vector<std::string> tokenize(const std::string& pattern){
    std::vector<std::string> tokens;
    size_t i = 0;

    while (i < pattern.size()){
        if (pattern[i] == '\\' && i + 1 < pattern.size()){
            tokens.push_back(pattern.substr(i, 2));
            i += 2;
        }

        else if(pattern[i] == '['){
          size_t end = pattern.find(']', i);
          tokens.push_back(pattern.substr(i, end - i + 1));
          i = end + 1;
        }

        else{
          tokens.push_back(std::string(1, pattern[i]));
          i++;
        }

      }
    return tokens;
}

bool matchSingle(const std::string& input_line, const std::string& pattern){
    if (pattern.length() == 1) {
        return input_line.find(pattern) != std::string::npos;
    }

    else if(pattern == "\\w"){
        for (char c :input_line){
            if (std::isalnum(c) || c == '_'){
              return true;
            }
        }
        return false;
    }

    else if(pattern == "\\d"){
        for (char c :input_line){
            if (std::isdigit(c)){
              return true;
            }
        }
        return false;
    }

    // postive character classes
    else if (pattern.front() == '[' && pattern.back() == ']'){
    std::string char_class = pattern.substr(1, pattern.size() -2);
    for (char c : input_line){
        if (char_class.find(c) != std::string::npos){
          return true;
        }
    }
    return false;
    }

    //negative character classes
    else if(pattern.front() == '[' && pattern[1] == '^' && pattern.back() == ']'){
      std::string char_class = pattern.substr(2, pattern.size() -3);
      for(char c : input_line){
        if (char_class.find(c) == std::string::npos){
          return true;
        }
      }
      return false;
    }


    else {
        throw std::runtime_error("Unhandled pattern " + pattern);
    }
}


bool match_pattern(const std::string& input_line, const std::string& pattern) {
    bool anchored_start = !pattern.empty() && pattern.front() == '^';

    std::string actual_pattern = anchored_start ? pattern.substr(1) : pattern;
    std::vector <std::string> tokens = tokenize(actual_pattern);

    if (tokens.empty()) {
        return true;
    }

    size_t start = 0;
    size_t end = anchored_start ? 1 : input_line.size();

    for(; start < end; start++){
        bool match = true;

        for(size_t i = 0; i < tokens.size(); i++){
            if(start + i >= input_line.size() || !matchSingle(std::string(1, input_line[start + i]), tokens[i])){
              match = false;
              break;
            }

        }
        if (match){
          return true;
        }
    }
    return false;
}

int main(int argc, char* argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string flag = argv[1];
    std::string pattern = argv[2];

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    std::string input_line;
    bool matched_any = false;

    try {
        while (std::getline(std::cin, input_line)) {
            if (match_pattern(input_line, pattern)) {
                std::cout << input_line << std::endl;
                matched_any = true;
            }
        }
        return matched_any ? 0 : 1;
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
