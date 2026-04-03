#include "GUIFile.hpp"
#include "GUIElement/GUIElementFactory.hpp"
#include <cstdlib>

struct Token {
    enum class Type { OpenTag, CloseTag, Value };
    Type type;
    std::string content;
};

static std::vector<Token> tokenize(const std::string& filename) {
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
            if (!tag.empty() && tag[0] == '/') {
                tokens.push_back({ Token::Type::CloseTag, tag.substr(1) });
            } else {
                tokens.push_back({ Token::Type::OpenTag, tag });
            }

        } else {
            std::string value(1, c);
            while (file.peek() != '<' && file.get(c)) {
                value += c;
            }
            size_t start = value.find_first_not_of(" \t\n\r");
            size_t end   = value.find_last_not_of(" \t\n\r");
            if (start != std::string::npos) {
                tokens.push_back({ Token::Type::Value, value.substr(start, end - start + 1) });
            }
        }
    }

    return tokens;
}

static bool validate(const std::vector<Token>& tokens) {
    bool foundLayout = false;
    for (const auto& token : tokens) {
        if (token.type == Token::Type::OpenTag) {
            if (token.content != "layout") {
                std::cerr << "Error: first tag must be <layout>, got <"
                          << token.content << ">" << std::endl;
                return false;
            }
            foundLayout = true;
            break;
        }
    }
    if (!foundLayout) {
        std::cerr << "Error: no <layout> tag found" << std::endl;
        return false;
    }

    bool foundLayoutClose = false;
    for (int i = (int)tokens.size() - 1; i >= 0; i--) {
        if (tokens[i].type == Token::Type::CloseTag) {
            if (tokens[i].content != "layout") {
                std::cerr << "Error: last closing tag must be </layout>, got </"
                          << tokens[i].content << ">" << std::endl;
                return false;
            }
            foundLayoutClose = true;
            break;
        }
    }
    if (!foundLayoutClose) {
        std::cerr << "Error: no </layout> closing tag found" << std::endl;
        return false;
    }

    static const std::vector<std::string> elementTags  = { "line", "box", "triangle", "layout" };
    static const std::vector<std::string> internalTags = { "ivec2", "ivec3", "x", "y", "z", "active" };

    auto isKnownTag = [](const std::string& tag, const std::vector<std::string>& list) {
        for (const auto& s : list) {
            if (s == tag) { return true; }
        }
        return false;
    };

    for (int i = 0; i < (int)tokens.size(); i++) {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "layout") {
            int j = i + 1;
            while (j < (int)tokens.size() &&
                   !(tokens[j].type == Token::Type::CloseTag && tokens[j].content == "layout")) {
                if (tokens[j].type == Token::Type::OpenTag &&
                    !isKnownTag(tokens[j].content, elementTags) &&
                    !isKnownTag(tokens[j].content, internalTags)) {
                    std::cerr << "Error: unknown tag <" << tokens[j].content
                              << "> found inside <layout>" << std::endl;
                    return false;
                }
                j++;
            }
        }
    }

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

static ivec2 extractIVec2(const std::vector<Token>& tokens, int& i) {
    int x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec2")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "x") { x = std::stoi(tokens[i + 1].content); }
            else if (tokens[i].content == "y") { y = std::stoi(tokens[i + 1].content); }
        }
        i++;
    }
    return ivec2(x, y);
}

static ivec3 extractIVec3(const std::vector<Token>& tokens, int& i) {
    int x = 0, y = 0, z = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec3")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "x") { x = std::stoi(tokens[i + 1].content); }
            else if (tokens[i].content == "y") { y = std::stoi(tokens[i + 1].content); }
            else if (tokens[i].content == "z") { z = std::stoi(tokens[i + 1].content); }
        }
        i++;
    }
    return ivec3(x, y, z);
}

static std::unique_ptr<Layout> extractLayout(const std::vector<Token>& tokens, int& i);

static std::unique_ptr<GUIElement> extractLine(const std::vector<Token>& tokens, int& i) {
    ivec2 start, end;
    ivec3 color;
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "line")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "ivec2") {
                ivec2 v = extractIVec2(tokens, i);
                (posCount == 0 ? start : end) = v;
                posCount++;
            } else if (tokens[i].content == "ivec3") {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createLine(start, end, color);
}

static std::unique_ptr<GUIElement> extractBox(const std::vector<Token>& tokens, int& i) {
    ivec2 corner1, corner2;
    ivec3 color;
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "box")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "ivec2") {
                ivec2 v = extractIVec2(tokens, i);
                (posCount == 0 ? corner1 : corner2) = v;
                posCount++;
            } else if (tokens[i].content == "ivec3") {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createBox(corner1, corner2, color);
}

static std::unique_ptr<GUIElement> extractTriangle(const std::vector<Token>& tokens, int& i) {
    ivec2 a, b, c;
    ivec3 color;
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "triangle")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "ivec2") {
                ivec2 v = extractIVec2(tokens, i);
                if      (posCount == 0) { a = v; }
                else if (posCount == 1) { b = v; }
                else                   { c = v; }
                posCount++;
            } else if (tokens[i].content == "ivec3") {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createTriangle(
        vec2(static_cast<float>(a.x), static_cast<float>(a.y)),
        vec2(static_cast<float>(b.x), static_cast<float>(b.y)),
        vec2(static_cast<float>(c.x), static_cast<float>(c.y)),
        color);
}

static std::unique_ptr<Layout> extractLayout(const std::vector<Token>& tokens, int& i) {
    std::unique_ptr<Layout> layout = createLayout(ivec2(0, 0), ivec2(0, 0), true);
    int posCount = 0;

    i++;  
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "layout")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if (tokens[i].content == "ivec2") {
                ivec2 v = extractIVec2(tokens, i);
                if (posCount == 0) { layout->setStart(v); }
                else               { layout->setEnd(v);   }
                posCount++;
            } else if (tokens[i].content == "active") {
                layout->setActive(tokens[i + 1].content == "true" ||
                                  tokens[i + 1].content == "1");
            } else if (tokens[i].content == "line")     { layout->add(extractLine    (tokens, i)); }
            else if   (tokens[i].content == "box")      { layout->add(extractBox     (tokens, i)); }
            else if   (tokens[i].content == "triangle") { layout->add(extractTriangle(tokens, i)); }
            else if   (tokens[i].content == "layout")   { layout->add(extractLayout  (tokens, i)); }
        }
        i++;
    }
    return layout;
}

static std::unique_ptr<Layout> parse(const std::vector<Token>& tokens) {
    for (int i = 0; i < (int)tokens.size(); i++) {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "layout") {
            return extractLayout(tokens, i);  // exactly one root layout per file
        }
    }
    return nullptr;
}

static void writeIVec2(std::ofstream& file, const ivec2& v, int depth) {
    std::string t(depth, '\t');
    file << t << "<ivec2>\n"
         << t << "\t<x>" << v.x << "</x>\n"
         << t << "\t<y>" << v.y << "</y>\n"
         << t << "</ivec2>\n";
}

static void writeIVec3(std::ofstream& file, const ivec3& v, int depth) {
    std::string t(depth, '\t');
    file << t << "<ivec3>\n"
         << t << "\t<x>" << v.x << "</x>\n"
         << t << "\t<y>" << v.y << "</y>\n"
         << t << "\t<z>" << v.z << "</z>\n"
         << t << "</ivec3>\n";
}

static void writeLayout(std::ofstream& file, const Layout& layout, int depth);

static void writeElement(std::ofstream& file, const GUIElement& elem, int depth) {
    std::string t(depth, '\t');

    if (const Line* l = dynamic_cast<const Line*>(&elem)) {
        file << t << "<line>\n";
        writeIVec2(file, l->getStart(), depth + 1);
        writeIVec2(file, l->getEnd(),   depth + 1);
        writeIVec3(file, l->getColor(), depth + 1);
        file << t << "</line>\n";

    } else if (const Box* b = dynamic_cast<const Box*>(&elem)) {
        file << t << "<box>\n";
        writeIVec2(file, b->getMinCorner(), depth + 1);
        writeIVec2(file, b->getMaxCorner(), depth + 1);
        writeIVec3(file, b->getColor(),     depth + 1);
        file << t << "</box>\n";

    } else if (const Triangle* tri = dynamic_cast<const Triangle*>(&elem)) {
        file << t << "<triangle>\n";
        writeIVec2(file, ivec2(static_cast<int>(tri->getAPos().x),
                               static_cast<int>(tri->getAPos().y)), depth + 1);
        writeIVec2(file, ivec2(static_cast<int>(tri->getBPos().x),
                               static_cast<int>(tri->getBPos().y)), depth + 1);
        writeIVec2(file, ivec2(static_cast<int>(tri->getCPos().x),
                               static_cast<int>(tri->getCPos().y)), depth + 1);
        writeIVec3(file, tri->getColor(), depth + 1);
        file << t << "</triangle>\n";

    } else if (const Layout* child = dynamic_cast<const Layout*>(&elem)) {
        writeLayout(file, *child, depth);
    }
}

static void writeLayout(std::ofstream& file, const Layout& layout, int depth) {
    std::string t(depth, '\t');
    file << t << "<layout>\n";
    writeIVec2(file, layout.getStart(), depth + 1);
    writeIVec2(file, layout.getEnd(),   depth + 1);
    file << t << "\t<active>" << (layout.isActive() ? "true" : "false") << "</active>\n";

    for (const auto& elem : layout.getContents()) {
        writeElement(file, *elem, depth + 1);
    }

    file << t << "</layout>\n";
}


// =====================
// GUIFile: I/O
// =====================

bool GUIFile::fileCheck(const std::string& filename) const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: File does not exist or is not readable: " << filename << std::endl;
        return false;
    }
    if (file.peek() == std::ifstream::traits_type::eof()) {
        std::cerr << "Error: File is empty: " << filename << std::endl;
        return false;
    }
    return true;
}

void GUIFile::LoadFile(std::string filename) {
    if (!fileCheck(filename)) {
        std::cerr << "Error: File does not exist or is not readable: " << filename << std::endl;
        exit(1);
    }

    std::vector<Token> tokens = tokenize(filename);
    if (tokens.empty()) return;

    if (!validate(tokens)) {
        std::cerr << "File is not valid XML" << std::endl;
        return;
    }

    root = parse(tokens);
}

void GUIFile::writeFile(std::string filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }

    if (root) {
        writeLayout(file, *root, 0);
    }

    file.close();
    std::cout << "Wrote to: " << filename << std::endl;
    clear();
}


// =====================
// GUIFile: Mutation
// =====================

void GUIFile::addLine(vec2 start, vec2 end, vec3 color) {
    if (root) root->add(createLine(
        ivec2(static_cast<int>(start.x), static_cast<int>(start.y)),
        ivec2(static_cast<int>(end.x),   static_cast<int>(end.y)),
        ivec3(static_cast<int>(color.x * 255),
              static_cast<int>(color.y * 255),
              static_cast<int>(color.z * 255))));
}

void GUIFile::addLine(ivec2 start, ivec2 end, ivec3 color) {
    if (root) root->add(createLine(start, end, color));
}

void GUIFile::addBox(vec2 min, vec2 max, vec3 color) {
    if (root) root->add(createBox(
        ivec2(static_cast<int>(min.x), static_cast<int>(min.y)),
        ivec2(static_cast<int>(max.x), static_cast<int>(max.y)),
        ivec3(static_cast<int>(color.x * 255),
              static_cast<int>(color.y * 255),
              static_cast<int>(color.z * 255))));
}

void GUIFile::addBox(ivec2 min, ivec2 max, ivec3 color) {
    if (root) root->add(createBox(min, max, color));
}

void GUIFile::addLayout(ivec2 start, ivec2 end, bool active) {
    if (root) root->add(createLayout(start, end, active));
}

void GUIFile::clear() {
    root.reset();  
}


// =====================
// GUIFile: Accessor
// =====================

const Layout* GUIFile::getRoot() const {
    return root.get();
}