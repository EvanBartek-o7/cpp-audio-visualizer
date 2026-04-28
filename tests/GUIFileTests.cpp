#include "../GUIFile.hpp"
#include "../GUIElement/GUIElementFactory.hpp"
#include "../GUIElement/Box.hpp"
#include "../GUIElement/Line.hpp"
#include "../GUIElement/Triangle.hpp"
#include "../GUIElement/Point.hpp"
#include "../GUIElement/Button.hpp"
#include "../GUIElement/VisualizerElement.hpp"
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


static const std::string DATA_DIR    = "xml/";
static const int         EXPECT_NONE = 0;
static const int         EXPECT_ONE  = 1;
static const int         EXPECT_TWO  = 2;
static const int         EXPECT_THREE = 3;


// ── Validation / error cases ──────────────────────────────────────────────────

static bool test_valid_minimal_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    if (g.getLayout() == nullptr)      { return false; }
    if (!g.getLayout()->getContents().empty()) { return false; }

    return true;
}

static bool test_missing_layout_open()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_missing_layout_open.xml");
    return g.getLayout() == nullptr;
}

static bool test_unknown_tag_inside_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_unknown_tag_inside_layout.xml");
    return g.getLayout() == nullptr;
}

static bool test_mismatched_tags()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_mismatched_tags.xml");
    return g.getLayout() == nullptr;
}

static bool test_unclosed_tag()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_unclosed_tag.xml");
    return g.getLayout() == nullptr;
}

static bool test_missing_layout_bounds()
{
    // Old-format file without <start>/<end>/<active> must be rejected
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_missing_layout_bounds.xml");
    return g.getLayout() == nullptr;
}


// ── Element loading ───────────────────────────────────────────────────────────

static bool test_load_line_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_line_int.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Line* l = dynamic_cast<const Line*>(g.getLayout()->getContents()[0].get());
    if (l == nullptr)        { return false; }
    if (l->getStart().x != 10)  { return false; }
    if (l->getStart().y != 20)  { return false; }
    if (l->getEnd().x   != 30)  { return false; }
    if (l->getEnd().y   != 40)  { return false; }
    if (l->getColor().x != 255) { return false; }
    if (l->getColor().y != 128) { return false; }
    if (l->getColor().z != 0)   { return false; }

    return true;
}

static bool test_load_line_float()
{
    // vec2 positions are truncated to ivec2 on load (dual parsing)
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_line_float.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Line* l = dynamic_cast<const Line*>(g.getLayout()->getContents()[0].get());
    if (l == nullptr)       { return false; }
    if (l->getStart().x != 1) { return false; }  // truncated from 1.5
    if (l->getStart().y != 2) { return false; }  // truncated from 2.5
    if (l->getEnd().x   != 3) { return false; }  // truncated from 3.5
    if (l->getEnd().y   != 4) { return false; }  // truncated from 4.5

    return true;
}

static bool test_load_box_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_int.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Box* b = dynamic_cast<const Box*>(g.getLayout()->getContents()[0].get());
    if (b == nullptr)            { return false; }
    if (b->getMinCorner().x != 0)   { return false; }
    if (b->getMinCorner().y != 0)   { return false; }
    if (b->getMaxCorner().x != 100) { return false; }
    if (b->getMaxCorner().y != 200) { return false; }
    if (b->getColor().x != 0)       { return false; }
    if (b->getColor().y != 255)     { return false; }
    if (b->getColor().z != 0)       { return false; }

    return true;
}

static bool test_load_box_float()
{
    // vec2 positions are truncated to ivec2 on load (dual parsing)
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_float.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Box* b = dynamic_cast<const Box*>(g.getLayout()->getContents()[0].get());
    if (b == nullptr)          { return false; }
    if (b->getMinCorner().x != 0) { return false; }
    if (b->getMinCorner().y != 0) { return false; }
    if (b->getMaxCorner().x != 5) { return false; }
    if (b->getMaxCorner().y != 5) { return false; }

    return true;
}

static bool test_load_point_int()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_point_int.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Point* p = dynamic_cast<const Point*>(g.getLayout()->getContents()[0].get());
    if (p == nullptr)         { return false; }
    if (p->getPos().x != 15)  { return false; }
    if (p->getPos().y != 25)  { return false; }
    if (p->getColor().x != 10) { return false; }
    if (p->getColor().y != 20) { return false; }
    if (p->getColor().z != 30) { return false; }

    return true;
}

static bool test_load_point_float()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_point_float.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Point* p = dynamic_cast<const Point*>(g.getLayout()->getContents()[0].get());
    if (p == nullptr)          { return false; }
    if (p->getPos().x != 7)    { return false; }
    if (p->getPos().y != 8)    { return false; }
    if (p->getColor().x != 128) { return false; }
    if (p->getColor().y != 128) { return false; }
    if (p->getColor().z != 128) { return false; }

    return true;
}

static bool test_load_triangle()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_triangle.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Triangle* t = dynamic_cast<const Triangle*>(g.getLayout()->getContents()[0].get());
    if (t == nullptr)           { return false; }
    if (t->getColor().y != 255) { return false; }

    return true;
}

static bool test_multiple_lines()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_multiple_lines.xml");

    if (g.getLayout() == nullptr)                                    { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_THREE)    { return false; }

    const Line* l0 = dynamic_cast<const Line*>(g.getLayout()->getContents()[0].get());
    const Line* l1 = dynamic_cast<const Line*>(g.getLayout()->getContents()[1].get());
    const Line* l2 = dynamic_cast<const Line*>(g.getLayout()->getContents()[2].get());

    if (l0 == nullptr || l1 == nullptr || l2 == nullptr) { return false; }
    if (l0->getStart().x != 0) { return false; }
    if (l1->getStart().x != 2) { return false; }
    if (l2->getStart().x != 4) { return false; }

    return true;
}

static bool test_mixed_elements()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_mixed_elements.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_THREE)  { return false; }

    bool hasLine  = dynamic_cast<const Line*>(g.getLayout()->getContents()[0].get())  != nullptr;
    bool hasBox   = dynamic_cast<const Box*>(g.getLayout()->getContents()[1].get())   != nullptr;
    bool hasPoint = dynamic_cast<const Point*>(g.getLayout()->getContents()[2].get()) != nullptr;

    return hasLine && hasBox && hasPoint;
}

static bool test_nested_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_nested_layout.xml");

    if (g.getLayout() == nullptr)                                 { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_TWO)  { return false; }

    const Box*    outer = dynamic_cast<const Box*>(g.getLayout()->getContents()[0].get());
    const Layout* inner = dynamic_cast<const Layout*>(g.getLayout()->getContents()[1].get());

    if (outer == nullptr || inner == nullptr) { return false; }
    if ((int)inner->getContents().size() != EXPECT_ONE) { return false; }

    const Point* p = dynamic_cast<const Point*>(inner->getContents()[0].get());
    if (p == nullptr) { return false; }

    return true;
}


// ── Layout bounds ─────────────────────────────────────────────────────────────

static bool test_layout_bounds_stored_as_ratios()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_valid_minimal_layout.xml");

    if (g.getLayout() == nullptr) { return false; }

    float startX = g.getLayout()->getStart().x;
    float startY = g.getLayout()->getStart().y;
    float endX   = g.getLayout()->getEnd().x;
    float endY   = g.getLayout()->getEnd().y;

    auto approx = [](float a, float b) { return (a - b < 0.001f) && (b - a < 0.001f); };
    if (!approx(startX, 0.0f)) { return false; }
    if (!approx(startY, 0.0f)) { return false; }
    if (!approx(endX,   1.0f)) { return false; }
    if (!approx(endY,   1.0f)) { return false; }

    return true;
}


// ── Roundtrip ────────────────────────────────────────────────────────────────

static bool test_roundtrip()
{
    const std::string roundtripFile = "tmp_roundtrip.xml";

    // Write a valid XML file by hand, reload it, verify structure
    std::ofstream ofs(roundtripFile);
    ofs << "<layout>\n"
        << "<start><x>0</x><y>0</y></start>\n"
        << "<end><x>1</x><y>1</y></end>\n"
        << "<active>1</active>\n"
        << "<box>\n"
        << "  <ivec2><x>10</x><y>10</y></ivec2>\n"
        << "  <ivec2><x>50</x><y>50</y></ivec2>\n"
        << "  <ivec3><x>255</x><y>0</y><z>0</z></ivec3>\n"
        << "</box>\n"
        << "<line>\n"
        << "  <ivec2><x>0</x><y>0</y></ivec2>\n"
        << "  <ivec2><x>100</x><y>100</y></ivec2>\n"
        << "  <ivec3><x>0</x><y>255</y><z>0</z></ivec3>\n"
        << "</line>\n"
        << "<point>\n"
        << "  <ivec2><x>20</x><y>20</y></ivec2>\n"
        << "  <ivec3><x>0</x><y>0</y><z>255</z></ivec3>\n"
        << "</point>\n"
        << "</layout>\n";
    ofs.close();

    GUIFile reader;
    reader.LoadFile(roundtripFile);
    std::remove(roundtripFile.c_str());

    if (reader.getLayout() == nullptr)                                    { return false; }
    if ((int)reader.getLayout()->getContents().size() != EXPECT_THREE)    { return false; }

    const Box*   b = dynamic_cast<const Box*>(reader.getLayout()->getContents()[0].get());
    const Line*  l = dynamic_cast<const Line*>(reader.getLayout()->getContents()[1].get());
    const Point* p = dynamic_cast<const Point*>(reader.getLayout()->getContents()[2].get());

    if (b == nullptr || l == nullptr || p == nullptr) { return false; }

    if (b->getMinCorner().x != 10)  { return false; }
    if (b->getMinCorner().y != 10)  { return false; }
    if (b->getMaxCorner().x != 50)  { return false; }
    if (l->getStart().x != 0)       { return false; }
    if (l->getEnd().x   != 100)     { return false; }
    if (p->getPos().x   != 20)      { return false; }
    if (p->getPos().y   != 20)      { return false; }

    return true;
}

static bool test_writefile_roundtrip()
{
    // Load a file, write it out, reload, and verify structure is preserved
    const std::string outFile = "tmp_writefile_roundtrip.xml";

    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_int.xml");
    if (g.getLayout() == nullptr) { return false; }

    g.writeFile(outFile);

    GUIFile g2;
    g2.LoadFile(outFile);
    std::remove(outFile.c_str());

    if (g2.getLayout() == nullptr)                                    { return false; }
    if ((int)g2.getLayout()->getContents().size() != EXPECT_ONE)      { return false; }

    const Box* b = dynamic_cast<const Box*>(g2.getLayout()->getContents()[0].get());
    if (b == nullptr)            { return false; }
    if (b->getMinCorner().x != 0)   { return false; }
    if (b->getMinCorner().y != 0)   { return false; }
    if (b->getMaxCorner().x != 100) { return false; }
    if (b->getMaxCorner().y != 200) { return false; }

    return true;
}


// ── Button loading ────────────────────────────────────────────────────────────

static bool test_load_button()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_button.xml");

    if (g.getLayout() == nullptr)                                 { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)   { return false; }

    const Button* b = dynamic_cast<const Button*>(g.getLayout()->getContents()[0].get());
    if (b == nullptr)                          { return false; }
    if (b->getMinCorner().x != 10)             { return false; }
    if (b->getMinCorner().y != 20)             { return false; }
    if (b->getMaxCorner().x != 80)             { return false; }
    if (b->getMaxCorner().y != 60)             { return false; }
    if (b->getColor().x != 255)                { return false; }
    if (b->getColor().y != 128)                { return false; }
    if (b->getColor().z != 0)                  { return false; }
    if (b->getName()           != "myBtn")     { return false; }
    if (b->getSoundFile()      != "click.wav") { return false; }
    if (b->getShowLayoutName() != "popupLayout") { return false; }

    return true;
}

static bool test_load_named_layout()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_named_layout.xml");

    if (g.getLayout() == nullptr)              { return false; }
    if (g.getLayout()->getName() != "rootLayout") { return false; }

    return true;
}

static bool test_button_writefile_roundtrip()
{
    const std::string outFile = "tmp_button_roundtrip.xml";

    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_button.xml");
    if (g.getLayout() == nullptr) { return false; }

    g.writeFile(outFile);

    GUIFile g2;
    g2.LoadFile(outFile);
    std::remove(outFile.c_str());

    if (g2.getLayout() == nullptr)                               { return false; }
    if ((int)g2.getLayout()->getContents().size() != EXPECT_ONE) { return false; }

    const Button* b = dynamic_cast<const Button*>(g2.getLayout()->getContents()[0].get());
    if (b == nullptr)                            { return false; }
    if (b->getMinCorner().x != 10)               { return false; }
    if (b->getMaxCorner().x != 80)               { return false; }
    if (b->getName()           != "myBtn")       { return false; }
    if (b->getSoundFile()      != "click.wav")   { return false; }
    if (b->getShowLayoutName() != "popupLayout") { return false; }

    return true;
}


// ── launchVisualizer button ───────────────────────────────────────────────────

static bool test_load_button_with_launchVisualizer()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_button_launch_visualizer.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Button* b = dynamic_cast<const Button*>(g.getLayout()->getContents()[0].get());
    if (b == nullptr)                   { return false; }
    if (!b->getLaunchVisualizer())      { return false; }
    if (b->getName() != "vizBtn")       { return false; }
    if (b->getSoundFile() != "click.wav") { return false; }

    return true;
}

// ── openFileDialog button ─────────────────────────────────────────────────────

static bool test_load_button_with_openFileDialog()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_button_open_file_dialog.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const Button* b = dynamic_cast<const Button*>(g.getLayout()->getContents()[0].get());
    if (b == nullptr)                  { return false; }
    if (!b->getOpenFileDialog())       { return false; }
    if (b->getName() != "fileBtn")     { return false; }
    if (b->getLaunchVisualizer())      { return false; }

    return true;
}

static bool test_button_openFileDialog_writefile_roundtrip()
{
    const std::string outFile = "tmp_openfiledialog_roundtrip.xml";

    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_button_open_file_dialog.xml");
    if (g.getLayout() == nullptr) { return false; }

    g.writeFile(outFile);

    GUIFile g2;
    g2.LoadFile(outFile);
    std::remove(outFile.c_str());

    if (g2.getLayout() == nullptr)                               { return false; }
    if ((int)g2.getLayout()->getContents().size() != EXPECT_ONE) { return false; }

    const Button* b = dynamic_cast<const Button*>(g2.getLayout()->getContents()[0].get());
    if (b == nullptr)              { return false; }
    if (!b->getOpenFileDialog())   { return false; }
    if (b->getName() != "fileBtn") { return false; }

    return true;
}

// ── visualizer element ────────────────────────────────────────────────────────

static bool test_load_visualizer_element()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_visualizer.xml");

    if (g.getLayout() == nullptr)                                  { return false; }
    if ((int)g.getLayout()->getContents().size() != EXPECT_ONE)    { return false; }

    const VisualizerElement* ve =
        dynamic_cast<const VisualizerElement*>(g.getLayout()->getContents()[0].get());
    if (ve == nullptr)                       { return false; }
    if (ve->getColorFile() != "color.bmp")   { return false; }
    if (ve->getBwFile()    != "bw.bmp")      { return false; }
    if (ve->getNumBars()   != 32)            { return false; }
    if (ve->getResx()      != 800)           { return false; }
    if (ve->getResy()      != 600)           { return false; }

    return true;
}

// ── clear ────────────────────────────────────────────────────────────────────

static bool test_clear()
{
    GUIFile g;
    g.LoadFile(DATA_DIR + "test_load_box_int.xml");
    if (g.getLayout() == nullptr) { return false; }

    g.clear();
    return g.getLayout() == nullptr;
}


// ── nonexistent file ──────────────────────────────────────────────────────────

static bool test_nonexistent_file()
{
    GUIFile g;
    g.LoadFile("this_file_does_not_exist_xyz.xml");
    return g.getLayout() == nullptr;
}


int main()
{
    RUN_TEST(test_valid_minimal_layout);
    RUN_TEST(test_missing_layout_open);
    RUN_TEST(test_unknown_tag_inside_layout);
    RUN_TEST(test_mismatched_tags);
    RUN_TEST(test_unclosed_tag);
    RUN_TEST(test_missing_layout_bounds);

    RUN_TEST(test_load_line_int);
    RUN_TEST(test_load_line_float);
    RUN_TEST(test_load_box_int);
    RUN_TEST(test_load_box_float);
    RUN_TEST(test_load_point_int);
    RUN_TEST(test_load_point_float);
    RUN_TEST(test_load_triangle);
    RUN_TEST(test_multiple_lines);
    RUN_TEST(test_mixed_elements);
    RUN_TEST(test_nested_layout);

    RUN_TEST(test_layout_bounds_stored_as_ratios);
    RUN_TEST(test_roundtrip);
    RUN_TEST(test_writefile_roundtrip);

    RUN_TEST(test_load_button);
    RUN_TEST(test_load_named_layout);
    RUN_TEST(test_button_writefile_roundtrip);
    RUN_TEST(test_load_button_with_launchVisualizer);
    RUN_TEST(test_load_button_with_openFileDialog);
    RUN_TEST(test_button_openFileDialog_writefile_roundtrip);
    RUN_TEST(test_load_visualizer_element);

    RUN_TEST(test_clear);
    RUN_TEST(test_nonexistent_file);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}
