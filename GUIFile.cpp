#include "GUIFile.hpp"
#include <fstream>
#include <sstream>
#include <vector>

struct Token {
    enum class Type { OpenTag, CloseTag, Value };
    Type type;
    std::string content; // e.g. "vec2", "x", "50.5"
};

std::vector<Token> tokenize(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<Token> tokens;

    if (!file) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return tokens;
    }

    char c;
    while (file.get(c)) {
        if (c == '<') {
            std::string tag;
            while (file.get(c) && c != '>') {
                tag += c;
            }
            // Check if it's a closing tag
            if (!tag.empty() && tag[0] == '/') {
                tokens.push_back({ Token::Type::CloseTag, tag.substr(1) });
            } else {
                tokens.push_back({ Token::Type::OpenTag, tag });
            }
        } else {
            // Accumulate a value, ignoring pure whitespace
            std::string value;
            value += c;
            while (file.peek() != '<' && file.get(c)) {
                value += c;
            }
            // Trim whitespace
            size_t start = value.find_first_not_of(" \t\n\r");
            size_t end = value.find_last_not_of(" \t\n\r");
            if (start != std::string::npos) {
                tokens.push_back({ Token::Type::Value, value.substr(start, end - start + 1) });
            }
        }
    }

    return tokens;
}

void FileChecker(std::string filename)
{

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: File does not exist or is not readable.\n";
        return;
    }

    if (file.peek() == std::ifstream::traits_type::eof()) {
        std::cerr << "Error: File is empty.\n";
        return;
    }
    file.close();
}

bool validate(const std::vector<Token>& tokens) {
    std::vector<std::string> stack;

    for (const auto& token : tokens) {
        if (token.type == Token::Type::OpenTag) {
            stack.push_back(token.content);
        } else if (token.type == Token::Type::CloseTag) {
            if (stack.empty()) {
                std::cerr << "Error: unexpected closing tag </" << token.content << ">" << std::endl;
                return false;
            }
            if (stack.back() != token.content) {
                std::cerr << "Error: expected </" << stack.back() 
                          << "> but got </" << token.content << ">" << std::endl;
                return false;
            }
            stack.pop_back();
        }
    }

    if (!stack.empty()) {
        std::cerr << "Error: unclosed tag <" << stack.back() << ">" << std::endl;
        return false;
    }

    return true;
}

void LoadFile(std::string filename) {
    auto tokens = tokenize(filename);
    if (tokens.empty()) return;

    if (!validate(tokens)) {
        std::cerr << "File is not valid XML" << std::endl;
        return;
    }

    // Next step: walk tokens and build your Line/Box/Point objects
}

GUIFile::GUIFile(std::string filename) 
    : n_file(filename) 
{
    FileChecker(filename);
    LoadFile(filename);
}

void GUIFile::test(){
    std::cout << "You loaded " << n_file << std::endl;
}

void GUIFile::getAll()
{

}

void GUIFile::getLines() 
{

}

void GUIFile::getBoxes() 
{

}

void GUIFile::getPoint() 
{

}