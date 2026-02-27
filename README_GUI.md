# SP26_Team00

# GUIFile
## Description
The GUIFile class parses files following the required XML schema

## Methods

### void LoadFile(std::string filename)
Loads and parses a layout file into internal storage.

### void writeFile(std::string filename)
Writes stored primitives to file following the required XML schema.

### void addLine(vec2 start, vec2  end, vec3  color), addLine(ivec2 start, ivec2 end, ivec3 color)
Stages a line to the file (only gets written when writeFile gets called)

### void addBox(vec2 min, vec2 max, vec3 color), addBox(ivec2 min, ivec2 max, ivec3 color)
Stages a box to the file (only gets written when writeFile gets called)

### void addPoint(vec2 pos, vec3 color), addPoint(ivec2 pos, ivec3 color)
Stages a point to the file (only gets written when writeFile gets called)

### void clear()
Removes all stored primitives

### const std::vector<Line>& getLines() const
Returns a reference to all Lines stored in the GUI

### const std::vector<Box>& getBoxes() const
Returns a reference to all Boxes stored

### const std::vector<Point>& getPoints() const
Returns a reference to all Point elements stored.

## UML Diagram
![GUIFile UML](Milestone003.drawio.png)
