#include "GUIFile.hpp"

struct Token {
    enum class Type { OpenTag, CloseTag, Value };
    Type type;
    std::string content; 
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

vec2 extractVec2(const std::vector<Token>& tokens, int& i) {
    float x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "vec2")) {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "x")
            x = std::stof(tokens[i + 1].content);
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "y")
            y = std::stof(tokens[i + 1].content);
        i++;
    }
    return vec2(x, y);  // using Tvec2<float> constructor
}

ivec2 extractIVec2(const std::vector<Token>& tokens, int& i) {
    int x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec2")) {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "x")
            x = std::stoi(tokens[i + 1].content);
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "y")
            y = std::stoi(tokens[i + 1].content);
        i++;
    }
    return ivec2(x, y);  // using Tvec2<int> constructor
}

vec3 extractVec3(const std::vector<Token>& tokens, int& i) {
    float x = 0, y = 0, z = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "vec3")) {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "x")
            x = std::stof(tokens[i + 1].content);
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "y")
            y = std::stof(tokens[i + 1].content);
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "z")
            z = std::stof(tokens[i + 1].content);
        i++;
    }
    return vec3(x, y, z);  // using Tvec3<float> constructor
}

ivec3 extractIVec3(const std::vector<Token>& tokens, int& i) {
    int x = 0, y = 0, z = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec3")) {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "x")
            x = std::stoi(tokens[i + 1].content);
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "y")
            y = std::stoi(tokens[i + 1].content);
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "z")
            z = std::stoi(tokens[i + 1].content);
        i++;
    }
    return ivec3(x, y, z);  // using Tvec3<int> constructor
}

// =====================
// Element Extractors
// =====================
Line extractLine(const std::vector<Token>& tokens, int& i) {
    Line line = {};
    int vec2Count = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "line")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if (tokens[i].content == "vec2") {
                vec2 v = extractVec2(tokens, i);
                if (vec2Count == 0) line.startF = v;
                else                line.endF   = v;
                vec2Count++;
                line.useIntPos = false;
            } else if (tokens[i].content == "ivec2") {
                ivec2 v = extractIVec2(tokens, i);
                if (vec2Count == 0) line.startI = v;
                else                line.endI   = v;
                vec2Count++;
                line.useIntPos = true;
            } else if (tokens[i].content == "vec3") {
                line.colorF      = extractVec3(tokens, i);
                line.useIntColor = false;
            } else if (tokens[i].content == "ivec3") {
                line.colorI      = extractIVec3(tokens, i);
                line.useIntColor = true;
            }
        }
        i++;
    }
    return line;
}

Box extractBox(const std::vector<Token>& tokens, int& i) {
    Box box = {};
    int vec2Count = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "box")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if (tokens[i].content == "vec2") {
                vec2 v = extractVec2(tokens, i);
                if (vec2Count == 0) box.minF = v;
                else                box.maxF = v;
                vec2Count++;
                box.useIntPos = false;
            } else if (tokens[i].content == "ivec2") {
                ivec2 v = extractIVec2(tokens, i);
                if (vec2Count == 0) box.minI = v;
                else                box.maxI = v;
                vec2Count++;
                box.useIntPos = true;
            } else if (tokens[i].content == "vec3") {
                box.colorF      = extractVec3(tokens, i);
                box.useIntColor = false;
            } else if (tokens[i].content == "ivec3") {
                box.colorI      = extractIVec3(tokens, i);
                box.useIntColor = true;
            }
        }
        i++;
    }
    return box;
}

Point extractPoint(const std::vector<Token>& tokens, int& i) {
    Point point = {};

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "point")) {
        if (tokens[i].type == Token::Type::OpenTag) {
            if (tokens[i].content == "vec2") {
                point.posF      = extractVec2(tokens, i);
                point.useIntPos = false;
            } else if (tokens[i].content == "ivec2") {
                point.posI      = extractIVec2(tokens, i);
                point.useIntPos = true;
            } else if (tokens[i].content == "vec3") {
                point.colorF      = extractVec3(tokens, i);
                point.useIntColor = false;
            } else if (tokens[i].content == "ivec3") {
                point.colorI      = extractIVec3(tokens, i);
                point.useIntColor = true;
            }
        }
        i++;
    }
    return point;
}


// =====================
// Main Parser
// =====================
void parse(const std::vector<Token>& tokens,
           std::vector<Line>&  lines,
           std::vector<Box>&   boxes,
           std::vector<Point>& points) {

    for (int i = 0; i < tokens.size(); i++) {
        if (tokens[i].type == Token::Type::OpenTag) {

            if (tokens[i].content == "line") {
                lines.push_back(extractLine(tokens, i));

            } else if (tokens[i].content == "box") {
                boxes.push_back(extractBox(tokens, i));

            } else if (tokens[i].content == "point") {
                points.push_back(extractPoint(tokens, i));
            }
        }
    }
}

// =====================
// Print helpers (to verify it worked)
// =====================
const std::vector<Line>& GUIFile::getLines(bool print) const {
    if (print) {
        for (int i = 0; i < lines.size(); i++) {
            const Line& l = lines[i];
            std::cout << "--- Line " << i << " ---" << std::endl;
            if (l.useIntPos) {
                std::cout << "  Start: " << l.startI.x << ", " << l.startI.y << std::endl;
                std::cout << "  End:   " << l.endI.x   << ", " << l.endI.y   << std::endl;
            } else {
                std::cout << "  Start: " << l.startF.x << ", " << l.startF.y << std::endl;
                std::cout << "  End:   " << l.endF.x   << ", " << l.endF.y   << std::endl;
            }
            if (l.useIntColor) {
                std::cout << "  Color: " << l.colorI.x << ", " << l.colorI.y << ", " << l.colorI.z << std::endl;
            } else {
                std::cout << "  Color: " << l.colorF.x << ", " << l.colorF.y << ", " << l.colorF.z << std::endl;
            }
        }
    }
    return lines;
}

const std::vector<Box>& GUIFile::getBoxes(bool print) const {
    if (print) {
        for (int i = 0; i < boxes.size(); i++) {
            const Box& b = boxes[i];
            std::cout << "--- Box " << i << " ---" << std::endl;
            if (b.useIntPos) {
                std::cout << "  Min: " << b.minI.x << ", " << b.minI.y << std::endl;
                std::cout << "  Max: " << b.maxI.x << ", " << b.maxI.y << std::endl;
            } else {
                std::cout << "  Min: " << b.minF.x << ", " << b.minF.y << std::endl;
                std::cout << "  Max: " << b.maxF.x << ", " << b.maxF.y << std::endl;
            }
            if (b.useIntColor) {
                std::cout << "  Color: " << b.colorI.x << ", " << b.colorI.y << ", " << b.colorI.z << std::endl;
            } else {
                std::cout << "  Color: " << b.colorF.x << ", " << b.colorF.y << ", " << b.colorF.z << std::endl;
            }
        }
    }
    return boxes;
}

const std::vector<Point>& GUIFile::getPoints(bool print) const {
    if (print) {
        for (int i = 0; i < points.size(); i++) {
            const Point& p = points[i];
            std::cout << "--- Point " << i << " ---" << std::endl;
            if (p.useIntPos) {
                std::cout << "  Pos: " << p.posI.x << ", " << p.posI.y << std::endl;
            } else {
                std::cout << "  Pos: " << p.posF.x << ", " << p.posF.y << std::endl;
            }
            if (p.useIntColor) {
                std::cout << "  Color: " << p.colorI.x << ", " << p.colorI.y << ", " << p.colorI.z << std::endl;
            } else {
                std::cout << "  Color: " << p.colorF.x << ", " << p.colorF.y << ", " << p.colorF.z << std::endl;
            }
        }
    }
    return points;
}

// =====================
// Verifiers Making sure valid file & code
// =====================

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

void GUIFile::LoadFile(std::string filename) {
    FileChecker(filename);

    lines.clear();
    boxes.clear();
    points.clear();

    auto tokens = tokenize(filename);
    if (tokens.empty()) return;

    if (!validate(tokens)) {
        std::cerr << "File is not valid XML" << std::endl;
        return;
    }
    parse(tokens, lines, boxes, points);

}

// =====================
// Float versions
// =====================
void GUIFile::addLine(vec2 start, vec2 end, vec3 color) {
    Line line = {};
    line.useIntPos   = false;
    line.startF      = start;
    line.endF        = end;
    line.useIntColor = false;
    line.colorF      = color;
    lines.push_back(line);
}

void GUIFile::addBox(vec2 min, vec2 max, vec3 color) {
    Box box = {};
    box.useIntPos   = false;
    box.minF        = min;
    box.maxF        = max;
    box.useIntColor = false;
    box.colorF      = color;
    boxes.push_back(box);
}

void GUIFile::addPoint(vec2 pos, vec3 color) {
    Point point = {};
    point.useIntPos   = false;
    point.posF        = pos;
    point.useIntColor = false;
    point.colorF      = color;
    points.push_back(point);
}

// =====================
// Int versions
// =====================
void GUIFile::addLine(ivec2 start, ivec2 end, ivec3 color) {
    Line line = {};
    line.useIntPos   = true;
    line.startI      = start;
    line.endI        = end;
    line.useIntColor = true;
    line.colorI      = color;
    lines.push_back(line);
}

void GUIFile::addBox(ivec2 min, ivec2 max, ivec3 color) {
    Box box = {};
    box.useIntPos   = true;
    box.minI        = min;
    box.maxI        = max;
    box.useIntColor = true;
    box.colorI      = color;
    boxes.push_back(box);
}

void GUIFile::addPoint(ivec2 pos, ivec3 color) {
    Point point = {};
    point.useIntPos   = true;
    point.posI        = pos;
    point.useIntColor = true;
    point.colorI      = color;
    points.push_back(point);
}

void GUIFile::writeFile(std::string filename) {
    std::ofstream file(filename);

    if (!file) {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }

    file << "<layout>" << std::endl;

    // =====================
    // Write Lines
    // =====================
    for (int i = 0; i < lines.size(); i++) {
        const Line& l = lines[i];
        file << "\t<line>" << std::endl;

        if (l.useIntPos) {
            // start ivec2
            file << "\t\t<ivec2>" << std::endl;
            file << "\t\t\t<x>" << l.startI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << l.startI.y << "</y>" << std::endl;
            file << "\t\t</ivec2>" << std::endl;
            // end ivec2
            file << "\t\t<ivec2>" << std::endl;
            file << "\t\t\t<x>" << l.endI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << l.endI.y << "</y>" << std::endl;
            file << "\t\t</ivec2>" << std::endl;
        } else {
            // start vec2
            file << "\t\t<vec2>" << std::endl;
            file << "\t\t\t<x>" << l.startF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << l.startF.y << "</y>" << std::endl;
            file << "\t\t</vec2>" << std::endl;
            // end vec2
            file << "\t\t<vec2>" << std::endl;
            file << "\t\t\t<x>" << l.endF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << l.endF.y << "</y>" << std::endl;
            file << "\t\t</vec2>" << std::endl;
        }

        if (l.useIntColor) {
            file << "\t\t<ivec3>" << std::endl;
            file << "\t\t\t<x>" << l.colorI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << l.colorI.y << "</y>" << std::endl;
            file << "\t\t\t<z>" << l.colorI.z << "</z>" << std::endl;
            file << "\t\t</ivec3>" << std::endl;
        } else {
            file << "\t\t<vec3>" << std::endl;
            file << "\t\t\t<x>" << l.colorF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << l.colorF.y << "</y>" << std::endl;
            file << "\t\t\t<z>" << l.colorF.z << "</z>" << std::endl;
            file << "\t\t</vec3>" << std::endl;
        }

        file << "\t</line>" << std::endl;
    }

    // =====================
    // Write Boxes
    // =====================
    for (int i = 0; i < boxes.size(); i++) {
        const Box& b = boxes[i];
        file << "\t<box>" << std::endl;

        if (b.useIntPos) {
            // min ivec2
            file << "\t\t<ivec2>" << std::endl;
            file << "\t\t\t<x>" << b.minI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << b.minI.y << "</y>" << std::endl;
            file << "\t\t</ivec2>" << std::endl;
            // max ivec2
            file << "\t\t<ivec2>" << std::endl;
            file << "\t\t\t<x>" << b.maxI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << b.maxI.y << "</y>" << std::endl;
            file << "\t\t</ivec2>" << std::endl;
        } else {
            // min vec2
            file << "\t\t<vec2>" << std::endl;
            file << "\t\t\t<x>" << b.minF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << b.minF.y << "</y>" << std::endl;
            file << "\t\t</vec2>" << std::endl;
            // max vec2
            file << "\t\t<vec2>" << std::endl;
            file << "\t\t\t<x>" << b.maxF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << b.maxF.y << "</y>" << std::endl;
            file << "\t\t</vec2>" << std::endl;
        }

        if (b.useIntColor) {
            file << "\t\t<ivec3>" << std::endl;
            file << "\t\t\t<x>" << b.colorI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << b.colorI.y << "</y>" << std::endl;
            file << "\t\t\t<z>" << b.colorI.z << "</z>" << std::endl;
            file << "\t\t</ivec3>" << std::endl;
        } else {
            file << "\t\t<vec3>" << std::endl;
            file << "\t\t\t<x>" << b.colorF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << b.colorF.y << "</y>" << std::endl;
            file << "\t\t\t<z>" << b.colorF.z << "</z>" << std::endl;
            file << "\t\t</vec3>" << std::endl;
        }

        file << "\t</box>" << std::endl;
    }

    // =====================
    // Write Points
    // =====================
    for (int i = 0; i < points.size(); i++) {
        const Point& p = points[i];
        file << "\t<point>" << std::endl;

        if (p.useIntPos) {
            file << "\t\t<ivec2>" << std::endl;
            file << "\t\t\t<x>" << p.posI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << p.posI.y << "</y>" << std::endl;
            file << "\t\t</ivec2>" << std::endl;
        } else {
            file << "\t\t<vec2>" << std::endl;
            file << "\t\t\t<x>" << p.posF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << p.posF.y << "</y>" << std::endl;
            file << "\t\t</vec2>" << std::endl;
        }

        if (p.useIntColor) {
            file << "\t\t<ivec3>" << std::endl;
            file << "\t\t\t<x>" << p.colorI.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << p.colorI.y << "</y>" << std::endl;
            file << "\t\t\t<z>" << p.colorI.z << "</z>" << std::endl;
            file << "\t\t</ivec3>" << std::endl;
        } else {
            file << "\t\t<vec3>" << std::endl;
            file << "\t\t\t<x>" << p.colorF.x << "</x>" << std::endl;
            file << "\t\t\t<y>" << p.colorF.y << "</y>" << std::endl;
            file << "\t\t\t<z>" << p.colorF.z << "</z>" << std::endl;
            file << "\t\t</vec3>" << std::endl;
        }

        file << "\t</point>" << std::endl;
    }

    file << "</layout>" << std::endl;
    file.close();

    std::cout << "Wrote to: " << filename << std::endl;
}
