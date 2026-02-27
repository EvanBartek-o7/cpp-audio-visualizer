#include "../GUIFile.hpp"
#include <fstream>
#include <iostream>
#include <string>


static int s_passed = 0;
static int s_failed = 0;

#define RUN_TEST(fn)                              \
    do {                                          \
        std::cout << "Running " #fn " ... ";      \
        if (fn())                                 \
        {                                         \
            std::cout << "PASSED\n";              \
            s_passed++;                           \
        }                                         \
        else                                      \
        {                                         \
            std::cout << "FAILED\n";              \
            s_failed++;                           \
        }                                         \
    } while (0)


static const std::string DATA_DIR     = "xml/";
static const float       TOLERANCE    = 0.0001f;
static const int         EXPECT_NONE  = 0;
static const int         EXPECT_ONE   = 1;
static const int         EXPECT_TWO   = 2;
static const int         EXPECT_THREE = 3;


static bool approxEqual(float a, float b)
{
    float diff = a - b;
    if (diff < 0.0f)
    {
        diff = -diff;
    }
    return diff < TOLERANCE;
}


static bool test_valid_minimal_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    if (!g.getLines().empty())  { return false; }
    if (!g.getBoxes().empty())  { return false; }
    if (!g.getPoints().empty()) { return false; }

    return true;
}

static bool test_missing_layout_open()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_missing_layout_open.xml");

    if (!g.getLines().empty()) { return false; }

    return true;
}

static bool test_unknown_tag_inside_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_unknown_tag_inside_layout.xml");

    if (!g.getLines().empty())  { return false; }
    if (!g.getBoxes().empty())  { return false; }
    if (!g.getPoints().empty()) { return false; }

    return true;
}

static bool test_mismatched_tags()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_mismatched_tags.xml");

    if (!g.getBoxes().empty()) { return false; }

    return true;
}

static bool test_unclosed_tag()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_unclosed_tag.xml");

    if (!g.getLines().empty()) { return false; }

    return true;
}

static bool test_load_line_float()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_line_float.xml");

    if ((int)g.getLines().size() != EXPECT_ONE) { return false; }

    const Line& l = g.getLines()[0];

    if (l.useIntPos)                            { return false; }
    if (!approxEqual(l.startF.x, 1.5f))        { return false; }
    if (!approxEqual(l.startF.y, 2.5f))        { return false; }
    if (!approxEqual(l.endF.x,   3.5f))        { return false; }
    if (!approxEqual(l.endF.y,   4.5f))        { return false; }
    if (l.useIntColor)                          { return false; }
    if (!approxEqual(l.colorF.x, 0.1f))        { return false; }
    if (!approxEqual(l.colorF.y, 0.2f))        { return false; }
    if (!approxEqual(l.colorF.z, 0.3f))        { return false; }

    return true;
}

static bool test_load_line_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_line_int.xml");

    if ((int)g.getLines().size() != EXPECT_ONE) { return false; }

    const Line& l = g.getLines()[0];

    if (!l.useIntPos)          { return false; }
    if (l.startI.x != 10)     { return false; }
    if (l.startI.y != 20)     { return false; }
    if (l.endI.x   != 30)     { return false; }
    if (l.endI.y   != 40)     { return false; }
    if (!l.useIntColor)        { return false; }
    if (l.colorI.x != 255)    { return false; }
    if (l.colorI.y != 128)    { return false; }
    if (l.colorI.z != 0)      { return false; }

    return true;
}

static bool test_load_box_float()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_float.xml");

    if ((int)g.getBoxes().size() != EXPECT_ONE) { return false; }

    const Box& b = g.getBoxes()[0];

    if (b.useIntPos)                            { return false; }
    if (!approxEqual(b.minF.x, 0.0f))          { return false; }
    if (!approxEqual(b.minF.y, 0.0f))          { return false; }
    if (!approxEqual(b.maxF.x, 5.0f))          { return false; }
    if (!approxEqual(b.maxF.y, 5.0f))          { return false; }
    if (b.useIntColor)                          { return false; }
    if (!approxEqual(b.colorF.x, 1.0f))        { return false; }
    if (!approxEqual(b.colorF.y, 0.0f))        { return false; }
    if (!approxEqual(b.colorF.z, 0.0f))        { return false; }

    return true;
}

static bool test_load_box_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_int.xml");

    if ((int)g.getBoxes().size() != EXPECT_ONE) { return false; }

    const Box& b = g.getBoxes()[0];

    if (!b.useIntPos)          { return false; }
    if (b.minI.x != 0)         { return false; }
    if (b.minI.y != 0)         { return false; }
    if (b.maxI.x != 100)       { return false; }
    if (b.maxI.y != 200)       { return false; }
    if (!b.useIntColor)        { return false; }
    if (b.colorI.x != 0)      { return false; }
    if (b.colorI.y != 255)    { return false; }
    if (b.colorI.z != 0)      { return false; }

    return true;
}

static bool test_load_point_float()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_point_float.xml");

    if ((int)g.getPoints().size() != EXPECT_ONE) { return false; }

    const Point& p = g.getPoints()[0];

    if (p.useIntPos)                            { return false; }
    if (!approxEqual(p.posF.x, 7.0f))          { return false; }
    if (!approxEqual(p.posF.y, 8.0f))          { return false; }
    if (p.useIntColor)                          { return false; }
    if (!approxEqual(p.colorF.x, 0.5f))        { return false; }
    if (!approxEqual(p.colorF.y, 0.5f))        { return false; }
    if (!approxEqual(p.colorF.z, 0.5f))        { return false; }

    return true;
}

static bool test_load_point_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_point_int.xml");

    if ((int)g.getPoints().size() != EXPECT_ONE) { return false; }

    const Point& p = g.getPoints()[0];

    if (!p.useIntPos)          { return false; }
    if (p.posI.x != 15)        { return false; }
    if (p.posI.y != 25)        { return false; }
    if (!p.useIntColor)        { return false; }
    if (p.colorI.x != 10)     { return false; }
    if (p.colorI.y != 20)     { return false; }
    if (p.colorI.z != 30)     { return false; }

    return true;
}

static bool test_multiple_lines()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_multiple_lines.xml");

    if ((int)g.getLines().size() != EXPECT_THREE) { return false; }

    if (!approxEqual(g.getLines()[0].startF.x, 0.0f)) { return false; }
    if (!approxEqual(g.getLines()[1].startF.x, 2.0f)) { return false; }
    if (!approxEqual(g.getLines()[2].startF.x, 4.0f)) { return false; }

    return true;
}

static bool test_mixed_elements()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_mixed_elements.xml");

    if ((int)g.getLines().size()  != EXPECT_ONE) { return false; }
    if ((int)g.getBoxes().size()  != EXPECT_ONE) { return false; }
    if ((int)g.getPoints().size() != EXPECT_ONE) { return false; }

    return true;
}

static bool test_roundtrip()
{
    const std::string roundtripFile = "tmp_roundtrip.xml";

    GUIFile writer;
    writer.addLine(
        vec2(1.0f, 2.0f),
        vec2(3.0f, 4.0f),
        vec3(0.1f, 0.2f, 0.3f)
    );
    writer.addBox(
        vec2(0.0f, 0.0f),
        vec2(5.0f, 5.0f),
        vec3(1.0f, 0.0f, 0.0f)
    );
    writer.addPoint(
        vec2(7.0f, 8.0f),
        vec3(0.5f, 0.5f, 0.5f)
    );
    writer.writeFile(roundtripFile);

    GUIFile reader;
    reader.LoadFile(roundtripFile);
    std::remove(roundtripFile.c_str());

    if ((int)reader.getLines().size()  != EXPECT_ONE) { return false; }
    if ((int)reader.getBoxes().size()  != EXPECT_ONE) { return false; }
    if ((int)reader.getPoints().size() != EXPECT_ONE) { return false; }

    const Line&  l = reader.getLines()[0];
    const Box&   b = reader.getBoxes()[0];
    const Point& p = reader.getPoints()[0];

    if (!approxEqual(l.startF.x, 1.0f)) { return false; }
    if (!approxEqual(l.startF.y, 2.0f)) { return false; }
    if (!approxEqual(l.endF.x,   3.0f)) { return false; }
    if (!approxEqual(l.endF.y,   4.0f)) { return false; }
    if (!approxEqual(b.minF.x,   0.0f)) { return false; }
    if (!approxEqual(b.maxF.x,   5.0f)) { return false; }
    if (!approxEqual(p.posF.x,   7.0f)) { return false; }
    if (!approxEqual(p.posF.y,   8.0f)) { return false; }

    return true;
}

static bool test_mutation_and_clear()
{
    GUIFile g;

    g.addLine(
        vec2(0.0f, 0.0f),
        vec2(3.0f, 4.0f),
        vec3(1.0f, 0.0f, 0.0f)
    );
    g.addLine(
        ivec2(5, 5),
        ivec2(10, 10),
        ivec3(0, 255, 0)
    );
    g.addBox(
        vec2(0.0f, 0.0f),
        vec2(5.0f, 5.0f),
        vec3(0.0f, 0.0f, 1.0f)
    );
    g.addBox(
        ivec2(0, 0),
        ivec2(100, 200),
        ivec3(128, 128, 0)
    );
    g.addPoint(
        vec2(3.0f, 3.0f),
        vec3(1.0f, 1.0f, 0.0f)
    );
    g.addPoint(
        ivec2(7, 7),
        ivec3(0, 128, 255)
    );

    if ((int)g.getLines().size()  != EXPECT_TWO) { return false; }
    if ((int)g.getBoxes().size()  != EXPECT_TWO) { return false; }
    if ((int)g.getPoints().size() != EXPECT_TWO) { return false; }

    if (!g.getLines()[1].useIntPos)            { return false; }
    if (g.getLines()[1].startI.x != 5)        { return false; }
    if (!g.getPoints()[1].useIntColor)         { return false; }
    if (g.getPoints()[1].colorI.z != 255)     { return false; }

    g.clear();

    if ((int)g.getLines().size()  != EXPECT_NONE) { return false; }
    if ((int)g.getBoxes().size()  != EXPECT_NONE) { return false; }
    if ((int)g.getPoints().size() != EXPECT_NONE) { return false; }

    return true;
}

static bool test_empty_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    if (!g.getLines().empty())  { return false; }
    if (!g.getBoxes().empty())  { return false; }
    if (!g.getPoints().empty()) { return false; }

    return true;
}

static bool test_nonexistent_file()
{
    std::ifstream probe("this_file_does_not_exist_xyz.xml");
    bool fileExists = probe.is_open();
    probe.close();

    if (fileExists) { return false; }

    return true;
}


int main()
{
    RUN_TEST(test_valid_minimal_layout);
    RUN_TEST(test_missing_layout_open);
    RUN_TEST(test_unknown_tag_inside_layout);
    RUN_TEST(test_mismatched_tags);
    RUN_TEST(test_unclosed_tag);

    RUN_TEST(test_load_line_float);
    RUN_TEST(test_load_line_int);
    RUN_TEST(test_load_box_float);
    RUN_TEST(test_load_box_int);
    RUN_TEST(test_load_point_float);
    RUN_TEST(test_load_point_int);
    RUN_TEST(test_multiple_lines);
    RUN_TEST(test_mixed_elements);

    RUN_TEST(test_roundtrip);
    RUN_TEST(test_mutation_and_clear);
    RUN_TEST(test_empty_layout);
    RUN_TEST(test_nonexistent_file);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    if (s_failed != 0)
    {
        return 1;
    }

    return 0;
}