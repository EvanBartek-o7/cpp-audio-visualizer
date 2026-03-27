#include "GUIFile.hpp"
#include <cstdlib>


// =====================
// Tokenizer
// =====================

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


// =====================
// Validator
// =====================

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

    // Only valid element tags directly inside <layout>
    static const std::vector<std::string> elementTags   = { "line", "box", "point", "layout" };
    static const std::vector<std::string> internalTags  = { "vec2", "ivec2", "vec3", "ivec3", "x", "y", "z" };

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

    // Balanced open/close tag check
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


// =====================
// Vec Extractors
// =====================

static vec2 extractVec2(const std::vector<Token>& tokens, int& i) {
    float x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "vec2")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "x") { 
                x = std::stof(tokens[i + 1].content); 
            }else if (tokens[i].content == "y") { 
                y = std::stof(tokens[i + 1].content); 
            }
        }
        i++;
    }
    return vec2(x, y);
}

static ivec2 extractIVec2(const std::vector<Token>& tokens, int& i) {
    int x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec2")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "x") { 
                x = std::stoi(tokens[i + 1].content); 
            }else if (tokens[i].content == "y") {
                y = std::stoi(tokens[i + 1].content); 
            }
        }
        i++;
    }
    return ivec2(x, y);
}

static vec3 extractVec3(const std::vector<Token>& tokens, int& i) {
    float x = 0, y = 0, z = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "vec3")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "x") { 
                x = std::stof(tokens[i + 1].content); 
            }else if (tokens[i].content == "y") { 
                y = std::stof(tokens[i + 1].content); 
            }else if (tokens[i].content == "z") { 
                z = std::stof(tokens[i + 1].content); 
            }
        }
        i++;
    }
    return vec3(x, y, z);
}

static ivec3 extractIVec3(const std::vector<Token>& tokens, int& i) {
    int x = 0, y = 0, z = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec3")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if      (tokens[i].content == "x") { 
                x = std::stoi(tokens[i + 1].content); 
            }else if (tokens[i].content == "y") { 
                y = std::stoi(tokens[i + 1].content); 
            }else if (tokens[i].content == "z") { 
                z = std::stoi(tokens[i + 1].content); 
            }
        }
        i++;
    }
    return ivec3(x, y, z);
}


// =====================
// Element Extractors
// =====================

// Shared helper: reads a vec2/ivec2 position pair and sets pos flags.
// 'count' tracks how many position vecs have been read (for start/end or min/max).
static void extractPosVec2(const std::vector<Token>& tokens, int& i, bool& useIntPos, int& count, vec2& aF, vec2& bF, ivec2& aI, ivec2& bI) {
    if (tokens[i].content == "vec2") {
        vec2 v = extractVec2(tokens, i);
        (count == 0 ? aF : bF) = v;
        count++;
        useIntPos = false;
    } else if (tokens[i].content == "ivec2") {
        ivec2 v = extractIVec2(tokens, i);
        (count == 0 ? aI : bI) = v;
        count++;
        useIntPos = true;
    }
}

// Shared helper: reads a vec3/ivec3 color and sets color flags.
static void extractColor(const std::vector<Token>& tokens, int& i, bool& useIntColor, vec3& colorF, ivec3& colorI) {
    if (tokens[i].content == "vec3") {
        colorF = extractVec3(tokens, i);
        useIntColor = false;
    } else if (tokens[i].content == "ivec3") {
        colorI = extractIVec3(tokens, i);
        useIntColor = true;
    }
}

static Line extractLine(const std::vector<Token>& tokens, int& i) {
    Line line  = {};
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "line")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            extractPosVec2(tokens, i, line.useIntPos, posCount, line.startF, line.endF, line.startI, line.endI);
            extractColor(tokens, i, line.useIntColor, line.colorF, line.colorI);
        }
        i++;
    }
    return line;
}

static Box extractBox(const std::vector<Token>& tokens, int& i) {
    Box box = {};
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "box")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            extractPosVec2(tokens, i, box.useIntPos, posCount, box.minF, box.maxF, box.minI, box.maxI);
            extractColor(tokens, i, box.useIntColor, box.colorF, box.colorI);
        }
        i++;
    }
    return box;
}

static Point extractPoint(const std::vector<Token>& tokens, int& i) {
    Point point = {};
    int posCount = 0;
    vec2  dummy2F; ivec2 dummy2I;  // unused second slot for shared helper

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "point")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            extractPosVec2(tokens, i, point.useIntPos, posCount, point.posF, dummy2F, point.posI, dummy2I);
            extractColor(tokens, i, point.useIntColor, point.colorF, point.colorI);
        }
        i++;
    }
    return point;
}


// =====================
// Parser
// =====================

static void parse(const std::vector<Token>& tokens, std::vector<Line>&  lines, std::vector<Box>&   boxes, std::vector<Point>& points, std::vector<Layout>& layouts) {
    for (int i = 0; i < (int)tokens.size(); i++) {
        if (tokens[i].type != Token::Type::OpenTag) { continue; }

        if (tokens[i].content == "line") { 
            lines.push_back(extractLine(tokens, i)); 
        }else if (tokens[i].content == "box")   { 
            boxes.push_back(extractBox(tokens, i)); 
        }else if (tokens[i].content == "point") { 
            points.push_back(extractPoint(tokens, i)); 
        }else if (tokens[i].content == "layout") {
	    layouts.push_back(extractPoint(tokens, i));
	}
	
    }
}


// =====================
// Write Helpers
// =====================

static void writeVec2(std::ofstream& file, const vec2& v) {
    file << "\t\t<vec2>\n"
         << "\t\t\t<x>" << v.x << "</x>\n"
         << "\t\t\t<y>" << v.y << "</y>\n"
         << "\t\t</vec2>\n";
}

static void writeIVec2(std::ofstream& file, const ivec2& v) {
    file << "\t\t<ivec2>\n"
         << "\t\t\t<x>" << v.x << "</x>\n"
         << "\t\t\t<y>" << v.y << "</y>\n"
         << "\t\t</ivec2>\n";
}

static void writeVec3(std::ofstream& file, const vec3& v) {
    file << "\t\t<vec3>\n"
         << "\t\t\t<x>" << v.x << "</x>\n"
         << "\t\t\t<y>" << v.y << "</y>\n"
         << "\t\t\t<z>" << v.z << "</z>\n"
         << "\t\t</vec3>\n";
}

static void writeIVec3(std::ofstream& file, const ivec3& v) {
    file << "\t\t<ivec3>\n"
         << "\t\t\t<x>" << v.x << "</x>\n"
         << "\t\t\t<y>" << v.y << "</y>\n"
         << "\t\t\t<z>" << v.z << "</z>\n"
         << "\t\t</ivec3>\n";
}

// Writes either vec2 or ivec2 pair (start+end, min+max)
static void writePosVec2Pair(std::ofstream& file, bool useInt, const vec2& aF, const vec2& bF, const ivec2& aI, const ivec2& bI){
    if (useInt) { 
        writeIVec2(file, aI); writeIVec2(file, bI); 
    }else { 
        writeVec2(file, aF);  writeVec2(file, bF);  
    }
}

// Writes either vec3 or ivec3 color
static void writeColor(std::ofstream& file, bool useInt, const vec3& colorF, const ivec3& colorI) {
    if (useInt) { 
        writeIVec3(file, colorI); 
    }else { 
        writeVec3(file, colorF); 
    }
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

    auto tokens = tokenize(filename);
    if (tokens.empty()) return;

    if (!validate(tokens)) {
        std::cerr << "File is not valid XML" << std::endl;
        return;
    }

    parse(tokens, lines, boxes, points, layouts);
}

void GUIFile::writeFile(std::string filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }

    file << "<layout>\n";

    for (const auto& l : lines) {
        file << "\t<line>\n";
        writePosVec2Pair(file, l.useIntPos,   l.startF, l.endF, l.startI, l.endI);
        writeColor (file, l.useIntColor, l.colorF, l.colorI);
        file << "\t</line>\n";
    }

    for (const auto& b : boxes) {
        file << "\t<box>\n";
        writePosVec2Pair(file, b.useIntPos,   b.minF, b.maxF, b.minI, b.maxI);
        writeColor (file, b.useIntColor, b.colorF, b.colorI);
        file << "\t</box>\n";
    }

    for (const auto& p : points) {
        file << "\t<point>\n";
        if (p.useIntPos) { writeIVec2(file, p.posI); }
        else { writeVec2 (file, p.posF); }
        writeColor(file, p.useIntColor, p.colorF, p.colorI);
        file << "\t</point>\n";
    }

    file << "</layout>\n";
    file.close();

    std::cout << "Wrote to: " << filename << std::endl;
    clear();
}


// =====================
// GUIFile: Mutation
// =====================

void GUIFile::addLine(vec2 start, vec2 end, vec3 color) {
    lines.push_back({ false, start, end, {}, {}, false, color, {} });
}

void GUIFile::addLine(ivec2 start, ivec2 end, ivec3 color) {
    lines.push_back({ true, {}, {}, start, end, true, {}, color });
}

void GUIFile::addBox(vec2 min, vec2 max, vec3 color) {
    boxes.push_back({ false, min, max, {}, {}, false, color, {} });
}

void GUIFile::addBox(ivec2 min, ivec2 max, ivec3 color) {
    boxes.push_back({ true, {}, {}, min, max, true, {}, color });
}

void GUIFile::addPoint(vec2 pos, vec3 color) {
    points.push_back({ false, pos, {}, false, color, {} });
}

void GUIFile::addPoint(ivec2 pos, ivec3 color) {
    points.push_back({ true, {}, pos, true, {}, color });
}

void GUIFile::addLayout(ivec2 start, ivec2 end, bool active) {
    layouts.push_back({ start, end, active });
}

void GUIFile::clear() {
    lines.clear();
    boxes.clear();
    points.clear();
    layouts.clear();
}


// =====================
// GUIFile: Accessors
// =====================

const std::vector<Line>&  GUIFile::getLines() const { 
    return lines;  
}
const std::vector<Box>&   GUIFile::getBoxes() const { 
    return boxes;  
}
const std::vector<Point>& GUIFile::getPoints() const { 
    return points; 
}
const std::vector<GUIFileLayout>&   GUIFile::getLayouts()   const {
    return layouts;
}
