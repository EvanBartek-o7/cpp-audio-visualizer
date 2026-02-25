#include "../GUIFile.hpp"
#include <iostream>

int main(){
    std::cout << "=== Use Case 1: Write and Read Float Layout ===" << std::endl;
    {
        GUIFile writer;
        writer.addLine(vec2(0.0f, 0.0f),    vec2(100.0f, 100.0f), vec3(255.0f, 0.0f, 0.0f));
        writer.addBox(vec2(10.0f, 10.0f),   vec2(50.0f, 50.0f),   vec3(0.0f, 255.0f, 0.0f));
        writer.addPoint(vec2(25.0f, 25.0f),                        vec3(0.0f, 0.0f, 255.0f));
        writer.writeFile("../XML_Files/usecase1.xml");

        GUIFile reader;
        reader.LoadFile("../XML_Files/usecase1.xml");

        Line  l = reader.getLines()[0];
        std::cout << "Line start: "  << l.startF.x << ", " << l.startF.y << std::endl;
        std::cout << "Line end: "    << l.endF.x   << ", " << l.endF.y   << std::endl;
        std::cout << "Line color: "  << l.colorF.x << ", " << l.colorF.y << ", " << l.colorF.z << std::endl;
    }

    // =====================
    // Use Case 2: Write an integer layout and read it back
    // =====================
    std::cout << "\n=== Use Case 2: Write and Read Integer Layout ===" << std::endl;
    {
        GUIFile writer;
        writer.addLine(ivec2(0, 0),    ivec2(100, 100), ivec3(255, 0, 0));
        writer.addBox(ivec2(10, 10),   ivec2(50, 50),   ivec3(0, 255, 0));
        writer.addPoint(ivec2(25, 25),                  ivec3(0, 0, 255));
        writer.writeFile("../XML_Files/usecase2.xml");

        GUIFile reader;
        reader.LoadFile("../XML_Files/usecase2.xml");

        Point p = reader.getPoints()[0];
        std::cout << "Point pos: "   << p.posI.x << ", " << p.posI.y << std::endl;
        std::cout << "Point color: " << p.colorI.x << ", " << p.colorI.y << ", " << p.colorI.z << std::endl;
    }

    // =====================
    // Use Case 3: Read the sample file from the spec
    // =====================
    std::cout << "\n=== Use Case 3: Read Spec Sample File ===" << std::endl;
    {
        GUIFile reader;
        reader.LoadFile("layout.xml");

        // check how many of each were parsed
        std::cout << "Lines parsed:  " << reader.getLines().size()  << std::endl;
        std::cout << "Boxes parsed:  " << reader.getBoxes().size()  << std::endl;
        std::cout << "Points parsed: " << reader.getPoints().size() << std::endl;

        // peek at the first box
        Box b = reader.getBoxes()[0];
        std::cout << "Box min: " << b.minF.x << ", " << b.minF.y << std::endl;
        std::cout << "Box max: " << b.maxF.x << ", " << b.maxF.y << std::endl;
    }

    // =====================
    // Use Case 4: Write multiple elements of the same type
    // =====================
    std::cout << "\n=== Use Case 4: Multiple Elements of Same Type ===" << std::endl;
    {
        GUIFile writer;
        writer.addLine(vec2(0.0f,  0.0f),  vec2(50.0f,  50.0f),  vec3(255.0f, 0.0f,   0.0f));
        writer.addLine(vec2(10.0f, 10.0f), vec2(60.0f,  60.0f),  vec3(0.0f,   255.0f, 0.0f));
        writer.addLine(vec2(20.0f, 20.0f), vec2(70.0f,  70.0f),  vec3(0.0f,   0.0f,   255.0f));
        writer.writeFile("../XML_Files/usecase4.xml");

        GUIFile reader;
        reader.LoadFile("../XML_Files/usecase4.xml");

        std::vector<Line> lines = reader.getLines();
        std::cout << "Total lines: " << lines.size() << std::endl;
        for (int i = 0; i < lines.size(); i++) {
            std::cout << "Line " << i << " start: " 
                      << lines[i].startF.x << ", " << lines[i].startF.y << std::endl;
        }
    }

    // =====================
    // Use Case 5: Try to write to an existing file
    // =====================
    std::cout << "\n=== Use Case 5: Block Overwrite of Existing File ===" << std::endl;
    {
        // write the file once
        GUIFile writer;
        writer.addPoint(vec2(5.0f, 5.0f), vec3(100.0f, 100.0f, 100.0f));
        writer.writeFile("../XML_Files/usecase5.xml");

        // try to write again to the same file
        GUIFile writer2;
        writer2.addPoint(vec2(99.0f, 99.0f), vec3(200.0f, 200.0f, 200.0f));
        writer2.writeFile("../XML_Files/usecase5.xml");  // should print error and not overwrite
    }
}


