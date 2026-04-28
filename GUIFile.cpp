#include "GUIFile.hpp"
#include "GUIElement/GUIElementFactory.hpp"
#include "GUIElement/Box.hpp"
#include "GUIElement/Line.hpp"
#include "GUIElement/Triangle.hpp"
#include "GUIElement/Point.hpp"
#include "GUIElement/Button.hpp"
#include "GUIElement/VisualizerElement.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>


// =====================
// Tokenizer
// =====================

struct Token {
    enum class Type { OpenTag, CloseTag, Value };
    Type type;
    std::string content;
};

static std::vector<Token> tokenize(const std::string& filename)
{
    std::ifstream file(filename);
    std::vector<Token> tokens;

    if (!file)
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return tokens;
    }

    char c;
    while (file.get(c))
    {
        if (c == '<')
        {
            std::string tag;
            while (file.get(c) && c != '>')
            {
                tag += c;
            }

            if (!tag.empty() && tag[0] == '/')
            {
                tokens.push_back({ Token::Type::CloseTag, tag.substr(1) });
            }
            else
            {
                tokens.push_back({ Token::Type::OpenTag, tag });
            }
        }
        else
        {
            std::string value(1, c);
            while (file.peek() != '<' && file.get(c))
            {
                value += c;
            }

            size_t start = value.find_first_not_of(" \t\n\r");
            size_t end   = value.find_last_not_of(" \t\n\r");
            if (start != std::string::npos)
            {
                tokens.push_back({ Token::Type::Value, value.substr(start, end - start + 1) });
            }
        }
    }

    return tokens;
}


// =====================
// Validator
// =====================

static bool validate(const std::vector<Token>& tokens)
{
    // First open tag must be <layout>
    bool foundLayout = false;
    for (const auto& token : tokens)
    {
        if (token.type == Token::Type::OpenTag)
        {
            if (token.content != "layout")
            {
                std::cerr << "Error: first tag must be <layout>, got <"
                          << token.content << ">" << std::endl;
                return false;
            }
            foundLayout = true;
            break;
        }
    }
    if (!foundLayout)
    {
        std::cerr << "Error: no <layout> tag found" << std::endl;
        return false;
    }

    // Last close tag must be </layout>
    bool foundLayoutClose = false;
    for (int i = (int)tokens.size() - 1; i >= 0; i--)
    {
        if (tokens[i].type == Token::Type::CloseTag)
        {
            if (tokens[i].content != "layout")
            {
                std::cerr << "Error: last closing tag must be </layout>, got </"
                          << tokens[i].content << ">" << std::endl;
                return false;
            }
            foundLayoutClose = true;
            break;
        }
    }
    if (!foundLayoutClose)
    {
        std::cerr << "Error: no </layout> closing tag found" << std::endl;
        return false;
    }

    // Valid element and internal tags
    static const std::vector<std::string> elementTags  = { "box", "line", "triangle", "point", "layout", "button", "visualizer" };
    static const std::vector<std::string> internalTags = { "vec2", "ivec2", "vec3", "ivec3", "x", "y", "z",
                                                           "start", "end", "active", "name", "sound", "showLayout",
                                                           "launchVisualizer", "openFileDialog", "colorFile", "bwFile", "numBars", "resx", "resy" };

    auto isKnownTag = [](const std::string& tag, const std::vector<std::string>& list) {
        for (const auto& s : list) { if (s == tag) { return true; } }
        return false;
    };

    // Check for unknown tags inside any <layout> block (depth-aware to handle nesting)
    for (int i = 0; i < (int)tokens.size(); i++)
    {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "layout")
        {
            int depth = 1;
            int j = i + 1;
            while (j < (int)tokens.size() && depth > 0)
            {
                if (tokens[j].type == Token::Type::OpenTag)
                {
                    if (tokens[j].content == "layout")
                    {
                        depth++;
                    }
                    else if (!isKnownTag(tokens[j].content, elementTags) &&
                             !isKnownTag(tokens[j].content, internalTags))
                    {
                        std::cerr << "Error: unknown tag <" << tokens[j].content
                                  << "> found inside <layout>" << std::endl;
                        return false;
                    }
                }
                else if (tokens[j].type == Token::Type::CloseTag && tokens[j].content == "layout")
                {
                    depth--;
                }
                j++;
            }
        }
    }

    // Every <layout> block must contain <start>, <end>, and <active> as direct children
    for (int i = 0; i < (int)tokens.size(); i++)
    {
        if (tokens[i].type == Token::Type::OpenTag && tokens[i].content == "layout")
        {
            bool hasStart  = false;
            bool hasEnd    = false;
            bool hasActive = false;

            int depth = 1;
            int j = i + 1;
            while (j < (int)tokens.size() && depth > 0)
            {
                if (tokens[j].type == Token::Type::OpenTag)
                {
                    if (tokens[j].content == "layout")
                    {
                        depth++;
                    }
                    else if (depth == 1)
                    {
                        if (tokens[j].content == "start")  { hasStart  = true; }
                        if (tokens[j].content == "end")    { hasEnd    = true; }
                        if (tokens[j].content == "active") { hasActive = true; }
                    }
                }
                else if (tokens[j].type == Token::Type::CloseTag && tokens[j].content == "layout")
                {
                    depth--;
                }
                j++;
            }

            if (!hasStart || !hasEnd || !hasActive)
            {
                std::cerr << "Error: <layout> must contain <start>, <end>, and <active>" << std::endl;
                return false;
            }
        }
    }

    // Balanced open/close tag check
    std::vector<std::string> stack;
    for (const auto& token : tokens)
    {
        if (token.type == Token::Type::OpenTag)
        {
            stack.push_back(token.content);
        }
        else if (token.type == Token::Type::CloseTag)
        {
            if (stack.empty())
            {
                std::cerr << "Error: unexpected closing tag </" << token.content << ">" << std::endl;
                return false;
            }
            if (stack.back() != token.content)
            {
                std::cerr << "Error: expected </" << stack.back()
                          << "> but got </" << token.content << ">" << std::endl;
                return false;
            }
            stack.pop_back();
        }
    }
    if (!stack.empty())
    {
        std::cerr << "Error: unclosed tag <" << stack.back() << ">" << std::endl;
        return false;
    }

    return true;
}


// =====================
// Vec Extractors
// =====================

static vec2 extractVec2(const std::vector<Token>& tokens, int& i)
{
    float x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "vec2"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if      (tokens[i].content == "x") { x = std::stof(tokens[i + 1].content); }
            else if (tokens[i].content == "y") { y = std::stof(tokens[i + 1].content); }
        }
        i++;
    }
    return vec2(x, y);
}

static ivec2 extractIVec2(const std::vector<Token>& tokens, int& i)
{
    int x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec2"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if      (tokens[i].content == "x") { x = std::stoi(tokens[i + 1].content); }
            else if (tokens[i].content == "y") { y = std::stoi(tokens[i + 1].content); }
        }
        i++;
    }
    return ivec2(x, y);
}

static ivec3 extractIVec3(const std::vector<Token>& tokens, int& i)
{
    int x = 0, y = 0, z = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "ivec3"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if      (tokens[i].content == "x") { x = std::stoi(tokens[i + 1].content); }
            else if (tokens[i].content == "y") { y = std::stoi(tokens[i + 1].content); }
            else if (tokens[i].content == "z") { z = std::stoi(tokens[i + 1].content); }
        }
        i++;
    }
    return ivec3(x, y, z);
}

// Reads a vec2 or ivec2 position tag, always returns as ivec2 (truncates floats).
static ivec2 extractAnyIVec2(const std::vector<Token>& tokens, int& i)
{
    if (tokens[i].content == "ivec2")
    {
        return extractIVec2(tokens, i);
    }
    vec2 v = extractVec2(tokens, i);
    return ivec2(static_cast<int>(v.x), static_cast<int>(v.y));
}


// =====================
// Element Extractors
// =====================

static std::unique_ptr<GUIElement> extractBox(const std::vector<Token>& tokens, int& i)
{
    ivec2 a, b;
    ivec3 color;
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "box"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "vec2" || tokens[i].content == "ivec2")
            {
                ivec2 v = extractAnyIVec2(tokens, i);
                (posCount == 0 ? a : b) = v;
                posCount++;
            }
            else if (tokens[i].content == "ivec3")
            {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createBox(a, b, color);
}

static std::unique_ptr<GUIElement> extractLine(const std::vector<Token>& tokens, int& i)
{
    ivec2 a, b;
    ivec3 color;
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "line"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "vec2" || tokens[i].content == "ivec2")
            {
                ivec2 v = extractAnyIVec2(tokens, i);
                (posCount == 0 ? a : b) = v;
                posCount++;
            }
            else if (tokens[i].content == "ivec3")
            {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createLine(a, b, color);
}

static std::unique_ptr<GUIElement> extractPoint(const std::vector<Token>& tokens, int& i)
{
    ivec2 pos;
    ivec3 color;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "point"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "vec2" || tokens[i].content == "ivec2")
            {
                pos = extractAnyIVec2(tokens, i);
            }
            else if (tokens[i].content == "ivec3")
            {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createPoint(pos, color);
}

static std::unique_ptr<GUIElement> extractTriangle(const std::vector<Token>& tokens, int& i)
{
    vec2 verts[3];
    ivec3 color;
    int vertCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "triangle"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "vec2")
            {
                if (vertCount < 3) { verts[vertCount++] = extractVec2(tokens, i); }
            }
            else if (tokens[i].content == "ivec3")
            {
                color = extractIVec3(tokens, i);
            }
        }
        i++;
    }
    return createTriangle(verts[0], verts[1], verts[2], color);
}


static std::unique_ptr<GUIElement> extractButton(const std::vector<Token>& tokens, int& i)
{
    ivec2       minCorner, maxCorner;
    ivec3       color;
    std::string name, sound, showLayout;
    bool        launchVisualizer = false;
    bool        openFileDialog   = false;
    int posCount = 0;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "button"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "vec2" || tokens[i].content == "ivec2")
            {
                ivec2 v = extractAnyIVec2(tokens, i);
                (posCount == 0 ? minCorner : maxCorner) = v;
                posCount++;
            }
            else if (tokens[i].content == "ivec3")
            {
                color = extractIVec3(tokens, i);
            }
            else if (tokens[i].content == "name")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) name = tokens[i].content;
            }
            else if (tokens[i].content == "sound")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) sound = tokens[i].content;
            }
            else if (tokens[i].content == "showLayout")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) showLayout = tokens[i].content;
            }
            else if (tokens[i].content == "launchVisualizer")
            {
                i++;
                if (tokens[i].type == Token::Type::Value)
                    launchVisualizer = (tokens[i].content == "true" || tokens[i].content == "1");
            }
            else if (tokens[i].content == "openFileDialog")
            {
                i++;
                if (tokens[i].type == Token::Type::Value)
                    openFileDialog = (tokens[i].content == "true" || tokens[i].content == "1");
            }
        }
        i++;
    }
    return createButton(minCorner, maxCorner, color, name, sound, showLayout, launchVisualizer, openFileDialog);
}

static std::unique_ptr<VisualizerElement> extractVisualizer(const std::vector<Token>& tokens, int& i)
{
    std::string colorFile, bwFile;
    int numBars = 64, resx = 960, resy = 540;

    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "visualizer"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "colorFile")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) colorFile = tokens[i].content;
            }
            else if (tokens[i].content == "bwFile")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) bwFile = tokens[i].content;
            }
            else if (tokens[i].content == "numBars")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) numBars = std::stoi(tokens[i].content);
            }
            else if (tokens[i].content == "resx")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) resx = std::stoi(tokens[i].content);
            }
            else if (tokens[i].content == "resy")
            {
                i++;
                if (tokens[i].type == Token::Type::Value) resy = std::stoi(tokens[i].content);
            }
        }
        i++;
    }
    return createVisualizerElement(resx, resy, numBars, colorFile, bwFile);
}


// =====================
// Recursive Parser
// =====================

static vec2 extractLayoutVec2(const std::vector<Token>& tokens, int& i, const std::string& tag)
{
    float x = 0, y = 0;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == tag))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if      (tokens[i].content == "x") { x = std::stof(tokens[i + 1].content); }
            else if (tokens[i].content == "y") { y = std::stof(tokens[i + 1].content); }
        }
        i++;
    }
    return vec2(x, y);
}

static std::unique_ptr<Layout> parseLayout(const std::vector<Token>& tokens, int& i)
{
    // i points at <layout>; advance past it
    i++;

    vec2        layoutStart, layoutEnd;
    bool        active = true;
    std::string layoutName;

    // First pass: scan for <start>, <end>, <active>, <name> to construct the Layout
    int saved = i;
    {
        int depth = 1;
        int j = i;
        while (j < (int)tokens.size() && depth > 0)
        {
            if (tokens[j].type == Token::Type::OpenTag)
            {
                if (tokens[j].content == "layout")
                {
                    depth++;
                }
                else if (depth == 1)
                {
                    if (tokens[j].content == "start")
                    {
                        j++;
                        layoutStart = extractLayoutVec2(tokens, j, "start");
                    }
                    else if (tokens[j].content == "end")
                    {
                        j++;
                        layoutEnd = extractLayoutVec2(tokens, j, "end");
                    }
                    else if (tokens[j].content == "active")
                    {
                        j++;
                        active = (std::stoi(tokens[j].content) != 0);
                    }
                    else if (tokens[j].content == "name")
                    {
                        j++;
                        if (tokens[j].type == Token::Type::Value)
                            layoutName = tokens[j].content;
                    }
                }
            }
            else if (tokens[j].type == Token::Type::CloseTag && tokens[j].content == "layout")
            {
                depth--;
            }
            j++;
        }
    }

    auto layout = createLayout(layoutStart, layoutEnd, active, layoutName);

    // Second pass from saved position: collect child elements
    i = saved;
    while (!(tokens[i].type == Token::Type::CloseTag && tokens[i].content == "layout"))
    {
        if (tokens[i].type == Token::Type::OpenTag)
        {
            if (tokens[i].content == "box")
            {
                i++;
                layout->add(extractBox(tokens, i));
            }
            else if (tokens[i].content == "line")
            {
                i++;
                layout->add(extractLine(tokens, i));
            }
            else if (tokens[i].content == "triangle")
            {
                i++;
                layout->add(extractTriangle(tokens, i));
            }
            else if (tokens[i].content == "point")
            {
                i++;
                layout->add(extractPoint(tokens, i));
            }
            else if (tokens[i].content == "layout")
            {
                // parseLayout advances i to the </layout> close tag
                layout->add(parseLayout(tokens, i));
                // the outer i++ will move past </layout>
            }
            else if (tokens[i].content == "button")
            {
                i++;
                layout->add(extractButton(tokens, i));
            }
            else if (tokens[i].content == "visualizer")
            {
                i++;
                layout->add(extractVisualizer(tokens, i));
            }
            // start, end, active, name: skip silently (handled in first pass)
        }
        i++;
    }
    // i now points at </layout> for this layout block

    return layout;
}


// =====================
// Write Helpers
// =====================

static void writeIVec2(std::ofstream& file, const std::string& indent, const ivec2& v)
{
    file << indent << "\t<ivec2>\n"
         << indent << "\t\t<x>" << v.x << "</x>\n"
         << indent << "\t\t<y>" << v.y << "</y>\n"
         << indent << "\t</ivec2>\n";
}

static void writeIVec3(std::ofstream& file, const std::string& indent, const ivec3& v)
{
    file << indent << "\t<ivec3>\n"
         << indent << "\t\t<x>" << v.x << "</x>\n"
         << indent << "\t\t<y>" << v.y << "</y>\n"
         << indent << "\t\t<z>" << v.z << "</z>\n"
         << indent << "\t</ivec3>\n";
}

static void writeVec2Tag(std::ofstream& file, const std::string& indent,
                         const std::string& tag, const vec2& v)
{
    file << indent << "<" << tag << ">\n"
         << indent << "\t<x>" << v.x << "</x>\n"
         << indent << "\t<y>" << v.y << "</y>\n"
         << indent << "</" << tag << ">\n";
}

static void writeBox(std::ofstream& file, const Box& box, const std::string& indent)
{
    file << indent << "<box>\n";
    writeIVec2(file, indent, box.getMinCorner());
    writeIVec2(file, indent, box.getMaxCorner());
    writeIVec3(file, indent, box.getColor());
    file << indent << "</box>\n";
}

static void writeLine(std::ofstream& file, const Line& line, const std::string& indent)
{
    file << indent << "<line>\n";
    writeIVec2(file, indent, line.getStart());
    writeIVec2(file, indent, line.getEnd());
    writeIVec3(file, indent, line.getColor());
    file << indent << "</line>\n";
}

static void writeTriangle(std::ofstream& file, const Triangle& tri, const std::string& indent)
{
    auto writeVec2Inline = [&](const vec2& v) {
        file << indent << "\t<vec2>\n"
             << indent << "\t\t<x>" << v.x << "</x>\n"
             << indent << "\t\t<y>" << v.y << "</y>\n"
             << indent << "\t</vec2>\n";
    };
    file << indent << "<triangle>\n";
    writeVec2Inline(tri.getAPos());
    writeVec2Inline(tri.getBPos());
    writeVec2Inline(tri.getCPos());
    writeIVec3(file, indent, tri.getColor());
    file << indent << "</triangle>\n";
}

static void writePoint(std::ofstream& file, const Point& pt, const std::string& indent)
{
    file << indent << "<point>\n";
    writeIVec2(file, indent, pt.getPos());
    writeIVec3(file, indent, pt.getColor());
    file << indent << "</point>\n";
}

static void writeVisualizer(std::ofstream& file, const VisualizerElement& vis, const std::string& indent)
{
    file << indent << "<visualizer>\n"
         << indent << "\t<colorFile>" << vis.getColorFile() << "</colorFile>\n"
         << indent << "\t<bwFile>"    << vis.getBwFile()    << "</bwFile>\n"
         << indent << "\t<numBars>"   << vis.getNumBars()   << "</numBars>\n"
         << indent << "\t<resx>"      << vis.getResx()      << "</resx>\n"
         << indent << "\t<resy>"      << vis.getResy()      << "</resy>\n"
         << indent << "</visualizer>\n";
}

static void writeButton(std::ofstream& file, const Button& btn, const std::string& indent)
{
    file << indent << "<button>\n";
    writeIVec2(file, indent, btn.getMinCorner());
    writeIVec2(file, indent, btn.getMaxCorner());
    writeIVec3(file, indent, btn.getColor());
    if (!btn.getName().empty())
        file << indent << "\t<name>" << btn.getName() << "</name>\n";
    if (!btn.getSoundFile().empty())
        file << indent << "\t<sound>" << btn.getSoundFile() << "</sound>\n";
    if (!btn.getShowLayoutName().empty())
        file << indent << "\t<showLayout>" << btn.getShowLayoutName() << "</showLayout>\n";
    if (btn.getLaunchVisualizer())
        file << indent << "\t<launchVisualizer>true</launchVisualizer>\n";
    if (btn.getOpenFileDialog())
        file << indent << "\t<openFileDialog>true</openFileDialog>\n";
    file << indent << "</button>\n";
}

static void writeLayout(std::ofstream& file, const Layout& layout, int depth)
{
    std::string indent(depth, '\t');
    file << indent << "<layout>\n";
    writeVec2Tag(file, indent, "start", layout.getStart());
    writeVec2Tag(file, indent, "end",   layout.getEnd());
    file << indent << "<active>" << (layout.isActive() ? 1 : 0) << "</active>\n";
    if (!layout.getName().empty())
        file << indent << "<name>" << layout.getName() << "</name>\n";

    for (const auto& e : layout.getContents())
    {
        if      (const Box*               b = dynamic_cast<const Box*>(e.get()))               { writeBox        (file, *b, indent); }
        else if (const Line*              l = dynamic_cast<const Line*>(e.get()))              { writeLine       (file, *l, indent); }
        else if (const Triangle*          t = dynamic_cast<const Triangle*>(e.get()))          { writeTriangle   (file, *t, indent); }
        else if (const Point*             p = dynamic_cast<const Point*>(e.get()))             { writePoint      (file, *p, indent); }
        else if (const Button*            b = dynamic_cast<const Button*>(e.get()))            { writeButton     (file, *b, indent); }
        else if (const VisualizerElement* v = dynamic_cast<const VisualizerElement*>(e.get())) { writeVisualizer (file, *v, indent); }
        else if (const Layout*            c = dynamic_cast<const Layout*>(e.get()))            { writeLayout     (file, *c, depth + 1); }
    }

    file << indent << "</layout>\n";
}


// =====================
// GUIFile: I/O
// =====================

bool GUIFile::fileCheck(const std::string& filename) const
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: File does not exist or is not readable: " << filename << std::endl;
        return false;
    }
    if (file.peek() == std::ifstream::traits_type::eof())
    {
        std::cerr << "Error: File is empty: " << filename << std::endl;
        return false;
    }
    return true;
}

void GUIFile::LoadFile(const std::string& filename)
{
    if (!fileCheck(filename))
    {
        return;
    }

    auto tokens = tokenize(filename);
    if (tokens.empty()) { return; }

    if (!validate(tokens))
    {
        std::cerr << "File is not valid XML" << std::endl;
        return;
    }

    // Find root <layout> open tag
    int i = 0;
    while (i < (int)tokens.size() &&
           !(tokens[i].type == Token::Type::OpenTag && tokens[i].content == "layout"))
    {
        i++;
    }

    if (i >= (int)tokens.size()) { return; }

    root = parseLayout(tokens, i);
}

void GUIFile::writeFile(const std::string& filename)
{
    if (!root)
    {
        std::cerr << "Error: nothing to write (no root layout)" << std::endl;
        return;
    }

    std::ofstream file(filename);
    if (!file)
    {
        std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }

    writeLayout(file, *root, 0);
    file.close();

    std::cout << "Wrote to: " << filename << std::endl;
}

Layout* GUIFile::getLayout() const
{
    return root.get();
}

void GUIFile::clear()
{
    root.reset();
}
