# SP26_Team00

# main.cpp
## Description
Run main demo with this for milestone 2:
```
g++ main.cpp Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT} -Wl,-rpath,${SDL3_ROOT} -lSDL3 -o main
./main
```
Press T to toggle a pretty colorful triangle on and off in the center of the screen.
---

# vec2 / ivec2
## Description
2D vector class. `vec2` uses float components, `ivec2` uses int components. Both support standard arithmetic, dot product, magnitude, and unit vector operations.

## Methods
### `vec2(float x, float y)` / `ivec2(int x, int y)`
Construct a 2D vector with given x and y components.

### `T dot(const Tvec2& other) const`
Returns the dot product of this vector with another.

### `float magnitude() const`
Returns the length of the vector. For `ivec2`, returns Manhattan distance instead.

### `Tvec2 unit() const`
Returns the unit vector. For `ivec2`, returns a sign vector (-1, 0, or 1 per component).

### Operators
`+`, `-`, `*` (scalar), `+=`, `-=`, `*=`, `==`, `[]`

---

# vec3 / ivec3
## Description
3D vector class. `vec3` uses float components, `ivec3` uses int components. Supports standard arithmetic, dot/cross products, magnitude, and unit vector operations.

## Methods
### `vec3(float x, float y, float z)` / `ivec3(int x, int y, int z)`
Construct a 3D vector with given x, y, and z components.

### `T dot(const Tvec3& other) const`
Returns the dot product of this vector with another.

### `Tvec3 cross(const Tvec3& other) const`
Returns the cross product of this vector with another.

### `float magnitude() const`
Returns the length of the vector. For `ivec3`, returns Manhattan distance instead.

### `Tvec3 unit() const`
Returns the unit vector. For `ivec3`, returns a sign vector (-1, 0, or 1 per component).

### Operators
`+`, `-`, `*` (scalar), `+=`, `-=`, `*=`, `==`, `[]`

---

# Matrix
## Description
3x3 float matrix class supporting multiplication and transposition.

## Methods
### `Matrix()`
Constructs a 3x3 zero matrix.

### `Matrix(float data[3][3])`
Constructs a matrix from a 2D float array.

### `Matrix operator*(const Matrix& other) const`
Returns the matrix product of this matrix and another.

### `Matrix transpose() const`
Returns the transpose of this matrix.

### `bool operator==(const Matrix& other) const`
Returns true if both matrices are component-wise equal.

---

# Screen
## Description
Manages an off-screen SDL surface with drawing primitives. Accepts both float (`vec2`/`vec3`) and integer (`ivec2`/`ivec3`) coordinate and color types. Copy construction and assignment are disabled.

## Methods
### `Screen(unsigned int width, unsigned int height)`
Creates a screen with the given pixel dimensions.

### `void setPixel(const vec2& position, const vec3& color)`
Sets a single pixel using float position and normalized float color (0.0–1.0 per channel).

### `void setPixel(const ivec2& position, const ivec3& color)`
Sets a single pixel using integer position and integer color (0–255 per channel).

### `void drawLine(const vec2& start, const vec2& end, const vec3& rgb)`
Draws a line between two float positions using Bresenham's algorithm.

### `void drawLine(const ivec2& start, const ivec2& end, const ivec3& rgb)`
Draws a line between two integer positions using Bresenham's algorithm.

### `void drawBox(const ivec2& minV, const ivec2& maxV, const ivec3& rgb)`
Draws a filled axis-aligned box between two integer corner positions.

### `void blitTo(SDL_Surface* destination) const`
Blits the internal surface onto the given SDL surface.

### `unsigned int getWidth() const`
Returns the screen width in pixels.

### `unsigned int getHeight() const`
Returns the screen height in pixels.

### `bool isValid() const`
Returns true if the internal SDL surface was created successfully.

# Triangle
## Description
A drawable filled triangle. Inherits from GUIElement. Rasterizes using bounding-box iteration and a point-in-triangle test via Screen::drawTriangle.

## Methods
### Triangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)
Constructs a triangle with three float vertices and the given color.

### void Draw(Screen& screen) const override
Draws the filled triangle onto the given screen.

### const vec2& getAPos() const
Returns a reference to vertex A.

### const vec2& getBPos() const
Returns a reference to vertex B.

### const vec2& getCPos() const
Returns a reference to vertex C.

### bool isPointInTriangle(vec2 p, vec2 a, vec2 b, vec2 c)
Returns true if point p lies inside or on the edge of the triangle defined by vertices a, b, c. Uses the 2D signed cross product (edge function) method.

# GUIFile
## Description
The GUIFile class parses files following the required XML schema

## Methods

### void LoadFile(std::string filename)
#### Arguments
filename, the path to the XML file to load
#### Behavior
Loads and parses a layout file into internal storage.

### void writeFile(std::string filename)
#### Arguments
filename, the path to the XML file to write
#### Behavior
Writes stored primitives to file following the required XML schema.

### void addLine(vec2 start, vec2  end, vec3  color), addLine(ivec2 start, ivec2 end, ivec3 color)
#### Arguments
- Intakes position and color
#### Behavior
Stages a line to the file (only gets written when writeFile gets called)

### void addBox(vec2 min, vec2 max, vec3 color), addBox(ivec2 min, ivec2 max, ivec3 color)
#### Arguments
- Intakes position and color
#### Behavior
Stages a box to the file (only gets written when writeFile gets called)

### void addPoint(vec2 pos, vec3 color), addPoint(ivec2 pos, ivec3 color)
#### Arugments
- Intakes position and color
#### Behavior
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
