#include "../GUIFile.hpp"
#include "../GUIElement/Line.hpp"
#include "../GUIElement/Box.hpp"
#include "../GUIElement/Layout.hpp"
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
static const int         EXPECT_NONE  = 0;
static const int         EXPECT_ONE   = 1;
static const int         EXPECT_TWO   = 2;
static const int         EXPECT_THREE = 3;

template <typename T>
static int countOfType(const GUIFile& g)
{
    const Layout* root = g.getRoot();
    if (!root) { return 0; }

    int count = 0;
    for (const auto& e : root->getContents())
    {
        if (dynamic_cast<const T*>(e.get())) { count++; }
    }
    return count;
}

template <typename T>
static const T* getNthOfType(const GUIFile& g, int n)
{
    const Layout* root = g.getRoot();
    if (!root) { return nullptr; }

    int count = 0;
    for (const auto& e : root->getContents())
    {
        const T* ptr = dynamic_cast<const T*>(e.get());
        if (ptr)
        {
            if (count == n) { return ptr; }
            count++;
        }
    }
    return nullptr;
}

static int totalElements(const GUIFile& g)
{
    const Layout* root = g.getRoot();
    if (!root) { return 0; }
    return static_cast<int>(root->getContents().size());
}

static bool test_valid_minimal_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    const Layout* root = g.getRoot();
    if (!root)                    { return false; }
    if (totalElements(g) != EXPECT_NONE) { return false; }

    return true;
}

static bool test_missing_layout_open()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_missing_layout_open.xml");

    if (g.getRoot() != nullptr) { return false; }

    return true;
}

static bool test_unknown_tag_inside_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_unknown_tag_inside_layout.xml");

    if (g.getRoot() != nullptr) { return false; }

    return true;
}

static bool test_mismatched_tags()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_mismatched_tags.xml");

    if (g.getRoot() != nullptr) { return false; }

    return true;
}

static bool test_unclosed_tag()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_unclosed_tag.xml");

    if (g.getRoot() != nullptr) { return false; }

    return true;
}

static bool test_load_line_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_line_int.xml");

    if (countOfType<Line>(g) != EXPECT_ONE) { return false; }

    const Line* l = getNthOfType<Line>(g, 0);
    if (!l)                      { return false; }
    if (l->getStart().x != 10)   { return false; }
    if (l->getStart().y != 20)   { return false; }
    if (l->getEnd().x   != 30)   { return false; }
    if (l->getEnd().y   != 40)   { return false; }
    if (l->getColor().x != 255)  { return false; }
    if (l->getColor().y != 128)  { return false; }
    if (l->getColor().z != 0)    { return false; }

    return true;
}

static bool test_load_box_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_int.xml");

    if (countOfType<Box>(g) != EXPECT_ONE) { return false; }

    const Box* b = getNthOfType<Box>(g, 0);
    if (!b)                          { return false; }
    if (b->getMinCorner().x != 0)    { return false; }
    if (b->getMinCorner().y != 0)    { return false; }
    if (b->getMaxCorner().x != 100)  { return false; }
    if (b->getMaxCorner().y != 200)  { return false; }
    if (b->getColor().x != 0)        { return false; }
    if (b->getColor().y != 255)      { return false; }
    if (b->getColor().z != 0)        { return false; }

    return true;
}

static bool test_multiple_lines()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_multiple_lines.xml");

    if (countOfType<Line>(g) != EXPECT_THREE) { return false; }

    const Line* l0 = getNthOfType<Line>(g, 0);
    const Line* l1 = getNthOfType<Line>(g, 1);
    const Line* l2 = getNthOfType<Line>(g, 2);
    if (!l0 || !l1 || !l2)          { return false; }
    if (l0->getStart().x != 0)      { return false; }
    if (l1->getStart().x != 2)      { return false; }
    if (l2->getStart().x != 4)      { return false; }

    return true;
}

static bool test_mixed_elements()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_mixed_elements.xml");

    if (countOfType<Line>(g) != EXPECT_ONE) { return false; }
    if (countOfType<Box>(g)  != EXPECT_ONE) { return false; }

    return true;
}

static bool test_roundtrip()
{
    const std::string roundtripFile = "tmp_roundtrip.xml";

    GUIFile writer;
    writer.addLine (ivec2(1,  2),   ivec2(3,   4),   ivec3(25,  51,  76));
    writer.addBox  (ivec2(0,  0),   ivec2(5,   5),   ivec3(255, 0,   0));
    writer.writeFile(roundtripFile);

    GUIFile reader;
    reader.LoadFile(roundtripFile);
    std::remove(roundtripFile.c_str());

    if (countOfType<Line>(reader) != EXPECT_ONE) { return false; }
    if (countOfType<Box> (reader) != EXPECT_ONE) { return false; }

    const Line* l = getNthOfType<Line>(reader, 0);
    const Box*  b = getNthOfType<Box> (reader, 0);
    if (!l || !b)                  { return false; }

    if (l->getStart().x != 1)      { return false; }
    if (l->getStart().y != 2)      { return false; }
    if (l->getEnd().x   != 3)      { return false; }
    if (l->getEnd().y   != 4)      { return false; }
    if (b->getMinCorner().x != 0)  { return false; }
    if (b->getMaxCorner().x != 5)  { return false; }

    return true;
}

static bool test_mutation_and_clear()
{
    GUIFile g;

    g.addLine(ivec2(0,  0),  ivec2(3,   4),   ivec3(255, 0,   0));
    g.addLine(ivec2(5,  5),  ivec2(10,  10),  ivec3(0,   255, 0));
    g.addBox (ivec2(0,  0),  ivec2(5,   5),   ivec3(0,   0,   255));
    g.addBox (ivec2(0,  0),  ivec2(100, 200), ivec3(128, 128, 0));

    if (countOfType<Line>(g) != EXPECT_TWO) { return false; }
    if (countOfType<Box> (g) != EXPECT_TWO) { return false; }

    const Line* l1 = getNthOfType<Line>(g, 1);
    if (!l1)                      { return false; }
    if (l1->getStart().x != 5)    { return false; }
    if (l1->getStart().y != 5)    { return false; }

    const Box* b1 = getNthOfType<Box>(g, 1);
    if (!b1)                          { return false; }
    if (b1->getMaxCorner().x != 100)  { return false; }
    if (b1->getMaxCorner().y != 200)  { return false; }

    g.clear();

    if (g.getRoot() != nullptr)  { return false; }

    return true;
}

static bool test_empty_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    const Layout* root = g.getRoot();
    if (!root)                           { return false; }
    if (totalElements(g) != EXPECT_NONE) { return false; }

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
static bool test_nested_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    g.addLayout(ivec2(10, 10), ivec2(100, 100), true);

    if (countOfType<Layout>(g) != EXPECT_ONE) { return false; }

    const Layout* child = getNthOfType<Layout>(g, 0);
    if (!child)                       { return false; }
    if (child->getStart().x != 10)    { return false; }
    if (child->getStart().y != 10)    { return false; }
    if (!child->isActive())           { return false; }

    return true;
}


int main()
{
    RUN_TEST(test_valid_minimal_layout);
    RUN_TEST(test_missing_layout_open);
    RUN_TEST(test_unknown_tag_inside_layout);
    RUN_TEST(test_mismatched_tags);
    RUN_TEST(test_unclosed_tag);

    RUN_TEST(test_load_line_int);
    RUN_TEST(test_load_box_int);
    RUN_TEST(test_multiple_lines);
    RUN_TEST(test_mixed_elements);

    RUN_TEST(test_roundtrip);
    RUN_TEST(test_mutation_and_clear);
    RUN_TEST(test_empty_layout);
    RUN_TEST(test_nonexistent_file);
    RUN_TEST(test_nested_layout);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    if (s_failed != 0)
    {
        return 1;
    }

    return 0;
}