# SP26_Team00

# main.cpp
## Description
Run main demo with this for milestone 2:
```
g++ main.cpp Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT} -Wl,-rpath,${SDL3_ROOT} -lSDL3 -o main
./main
```
Press T to toggle a pretty colorful triangle on and off in the center of the screen.(removed temporarily)
---

# Real-Time FFT Visualizer
## Description
Selecting a WAV file and clicking **Launch Visualizer** starts simultaneous audio playback and a live frequency-bar display. A 2048-sample Hanning-windowed FFT runs every frame (~30 fps), mapping the current playback window into 64 log-spaced frequency bands (40 Hz – 20 kHz). Bar heights reflect real amplitude — silence produces near-zero bars; loud transients fill the display.

If no WAV file is loaded, the visualizer falls back to displaying a pre-rendered BMP spectrogram (the original Audacity-export workflow).

## Controls
| Key | Action |
|-----|--------|
| ESC | Stop audio and return to the main menu |
| P | Pause / resume the BMP spectrogram (live FFT mode is always real-time) |
| SPACE | Toggle color / greyscale in BMP mode |

## XML configuration
```xml
<visualizer>
    <colorFile>path/to/color.bmp</colorFile>   <!-- optional BMP fallback -->
    <bwFile>path/to/bw.bmp</bwFile>            <!-- optional BMP fallback -->
    <numBars>64</numBars>
    <resx>960</resx>
    <resy>540</resy>
</visualizer>
```
`colorFile` and `bwFile` are only used when no WAV file has been selected.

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

# GUIElement
## Description
Abstract base class for all drawable GUI elements. Provides a unique auto-incremented ID and a color to every element. Cannot be instantiated directly — use GUIElementFactory instead.

## Instantiation
GUIElement is abstract. Use the factory functions to create concrete elements:

## Methods
### int getId() const
Returns the unique ID assigned to this element at construction. IDs are auto-incremented globally across all GUIElement instances.

### const ivec3& getColor() const
Returns a reference to the element's color.

### virtual void Draw(Screen& screen) const = 0
Pure virtual. Draws the element onto the given screen. Implemented by each concrete subclass. intakes a reference to the screen that element gets drawn on.

# GUIElementFactory
## Description
Provides free functions for constructing all GUIElement subclasses. Centralises creation logic and returns smart pointers — ownership is transferred to the caller. All created elements receive a unique ID automatically via GUIElement's ID system.

## Example Usage
```cpp
#include "GUIElement/GUIElementFactory.hpp"

auto root = createLayout({0,0}, {800,600}, true);

root->add(createBox({10,10}, {100,100}, {255,0,0}));
root->add(createLine({0,0}, {200,0}, {255,255,255}));
root->add(createTriangle({50,0}, {0,100}, {100,0}, {0,255,0}));

auto child = createLayout({200,150}, {500,450}, true);
child->add(createBox({0,0}, {50,50}, {0,0,255}));
root->add(std::move(child));

root->Draw(screen, vec2(0,0));
```

## Functions
### `std::unique_ptr<GUIElement> createBox(const ivec2& corner1, const ivec2& corner2, const ivec3& color)`
Creates a Box. Corner order does not matter.

### `std::unique_ptr<GUIElement> createLine(const ivec2& start, const ivec2& end, const ivec3& color)`
Creates a Line between start and end.

### `std::unique_ptr<GUIElement> createTriangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)`
Creates a Triangle from three float vertices. Note that Triangle uses `vec2` (float) while Box and Line use `ivec2` (int).

### `std::unique_ptr<Layout> createLayout(const ivec2& start, const ivec2& end, bool active)`
Creates a Layout with the given bounds and active state. Returns `unique_ptr<Layout>` (not `GUIElement`) so that `add()`, `setActive()`, and `isActive()` are accessible without downcasting.

# Layout
## Description
A hierarchical container of GUI space. Inherits from GUIElement. A Layout defines a rectangular region of the screen via a start and end position, holds a collection of GUIElement pointers (which may include nested Layouts), and has an active/inactive state that controls whether its contents are drawn.

When `Draw` is called on a Layout, it accumulates its own `start` position into the incoming offset and passes the result down to every element in its contents. This means all child element coordinates are relative to their parent Layout's origin. Inactive Layouts and all their children are skipped entirely.

## Nesting behavior
Layouts form a tree. A root Layout is drawn with an offset of `vec2(0, 0)`. Each nested child Layout adds its own `start` to the accumulated offset before passing it further down. This ensures that a Box placed at `(10, 10)` inside a Layout starting at `(100, 100)` draws at `(110, 110)` in screen space.
```
Root Layout (start: 0,0)
├── Box at (10,10)        → draws at (10,10)
└── Child Layout (start: 100,100)
    ├── Box at (10,10)    → draws at (110,110)
    └── Line (0,0)→(50,0) → draws at (100,100)→(150,100)
```

## Instantiation
Use `createLayout` from GUIElementFactory, or construct directly:
```cpp
Layout root(ivec2(0, 0), ivec2(800, 600), true);
```

## Methods
### `Layout(const ivec2& start, const ivec2& end, bool active)`
Constructs a Layout with the given screen-space bounds and initial active state.

### `void Draw(Screen& screen, const vec2& offset) const override`
If inactive, returns immediately. Otherwise accumulates `start` into `offset` and calls `Draw` on every element in contents with the new offset.

### `void add(std::unique_ptr<GUIElement> element)`
Adds a GUIElement (or nested Layout) to this Layout's contents. Layout takes ownership via `unique_ptr`.

### `void setActive(bool state)`
Sets the active state. An inactive Layout and all its children are skipped during rendering.

### `bool isActive() const`
Returns the current active state.

### `const ivec2& getStart() const`
Returns the Layout's start (top-left) position.

### `const ivec2& getEnd() const`
Returns the Layout's end (bottom-right) position.

## UML
![Layout UML](docs/layout_uml.drawio.png)

# Line
## Description
A drawable line segment between two integer points. Inherits from GUIElement. Delegates rendering to Screen::drawLine.

## Instantiation
Use the factory function createLine

## Methods
### Line(const ivec2& start, const ivec2& end, const ivec3& color)
Constructs a line from start to end with the given color.

### void Draw(Screen& screen, const vec2& offset) const override
Draws the line segment onto the given screen, offset by the given layout-space offset.

### const ivec2& getStart() const
Returns a reference to the start point.

### const ivec2& getEnd() const
Returns a reference to the end point.

### const ivec3& getColor() const
Returns a reference to the line's color.


# Box
## Description
A drawable filled axis-aligned rectangle defined by two corner points. Inherits from GUIElement. Corner order does not matter — min and max corners are resolved at construction. Delegates rendering to Screen::drawBox.

## Instantiation
Use the factory function createBox

## Methods
### Box(const ivec2& corner1, const ivec2& corner2, const ivec3& color)
Constructs a box from any two opposite corners. Min and max corners are computed automatically, so corner order does not matter.

### void Draw(Screen& screen, const vec2& offset) const override
Draws the filled rectangle onto the given screen, offset by the given layout-space offset.

### const ivec2& getMinCorner() const
Returns a reference to the top-left (minimum) corner.

### const ivec2& getMaxCorner() const
Returns a reference to the bottom-right (maximum) corner.

### const ivec3& getColor() const
Returns a reference to the box's color.


# Triangle
## Description
A drawable filled triangle. Inherits from GUIElement. Rasterizes using bounding-box iteration and a point-in-triangle test via Screen::drawTriangle.

## Instantiation
Use the factory function createTriangle

## Methods
### Triangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& color)
Constructs a triangle with three float vertices and the given color.

### void Draw(Screen& screen, const vec2& offset) const override
Draws the filled triangle onto the given screen, offset by the given layout-space offset.

### const vec2& getAPos() const
Returns a reference to vertex A.

### const vec2& getBPos() const
Returns a reference to vertex B.

### const vec2& getCPos() const
Returns a reference to vertex C.

### const ivec3& getColor() const
Returns a reference to the triangle's color.

### static bool isPointInTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c, const vec2& offset)
Returns true if point `p` lies inside or on the edge of the triangle defined by vertices `a`, `b`, `c` after applying `offset` to the vertices. The offset must always be provided since a Triangle always lives inside a Layout — pass `vec2(0,0)` only in tests that operate outside a layout context.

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
![GUIFile UML](docs/Milestone003.drawio.png)

---

# WAV File Selector

## Description
A blue button in the main layout opens a native file picker dialog. The selected WAV file is stored and used when **Launch Visualizer** is clicked — playback and live FFT analysis start together at that point. The dialog is platform-specific — no SDL file dialog API is used.

## Usage
1. Click the blue **Select File** button to choose a `.wav` file.
2. Click the orange **Launch Visualizer** button to start playback and the real-time FFT display simultaneously.

## Platform support & dependencies

| Platform | Dialog used | Extra dependency |
|----------|-------------|-----------------|
| WSL2 | Windows Forms via `powershell.exe`, path converted with `wslpath` | None — both are built into WSL2 |
| Linux (GNOME) | `zenity` | `sudo apt install zenity` (pre-installed on most GNOME desktops) |
| Linux (KDE) | `kdialog` (automatic fallback if zenity is absent) | `sudo apt install kdialog` |
| macOS | `osascript` (Finder picker) | None — built into macOS |

On Linux the app tries `zenity` first, then falls back to `kdialog`. If neither is installed, clicking the button does nothing.

## XML configuration
Add `<openFileDialog>true</openFileDialog>` inside any `<button>` block to make that button open the file picker:

```xml
<button>
    <ivec2><x>380</x><y>320</y></ivec2>
    <ivec2><x>580</x><y>400</y></ivec2>
    <ivec3><x>0</x><y>100</y><z>200</z></ivec3>
    <name>fileSelectBtn</name>
    <openFileDialog>true</openFileDialog>
</button>
```

---

# SoundPlayer
## Description
Singleton that manages audio playback via SDL3's audio stream API. Decodes any WAV file to **F32 mono 44100 Hz** on load, plays it through a callback-driven stream, and exposes the decoded sample buffer for real-time FFT analysis.

## Threading model
SDL creates a dedicated audio thread that calls `audioCallback` whenever the hardware needs more samples. `playbackOffset_` (an `std::atomic<int>`) is the only value written by the audio thread; the main thread reads it to position the FFT window. `samples_` (the decoded PCM buffer) is only accessed by the main thread and is guarded by `playing_.store(false)` + `SDL_PauseAudioStreamDevice` before any modification, ensuring the callback has exited before the buffer changes.

## Audio pipeline
```
SDL_LoadWAV  →  SDL_ConvertAudioSamples (→ F32 mono 44100)  →  samples_  (FFT source)
                                                             →  callback feeds stream  →  hardware
```

## Methods
### `static SoundPlayer& getInstance()`
Returns the global singleton instance.

### `void play(const std::string& wavFile)`
Loads and decodes the WAV file. Stops any current playback safely, converts to F32 mono 44100, stores in `samples_`, then arms the callback and resumes the device. Audio starts without blocking the caller on format conversion.

### `void stop()`
Stops playback and clears the sample buffer. Safe to call from the main thread at any time.

### `void shutdown()`
Destroys the audio stream. Call once before `SDL_Quit()`.

### `const std::vector<float>& getSamples() const`
Returns the full decoded F32 mono buffer. Non-empty only while a file is loaded.

### `int getCurrentSampleOffset() const`
Returns `playbackOffset_` — the index of the sample the hardware is currently playing. Updated by the audio callback in real time; no wall-clock estimation involved.

---

# FFTAnalyzer
## Description
Header-only namespace (`FFTAnalyzer.hpp`) providing a single function that computes real-time frequency magnitudes from a PCM sample buffer. No external dependencies — uses only `<complex>`, `<vector>`, `<cmath>`, and `<algorithm>`.

## Algorithm
1. Extract a 2048-sample window centred on `centerSample` (zero-padded at edges).
2. Apply a pre-computed Hanning window (cached as a `static` local after the first call).
3. Run an in-place Cooley-Tukey radix-2 FFT.
4. Compute log magnitude: `log(1 + |X[k]|)` for positive frequencies.
5. Map into `numBars` log-spaced bands from 40 Hz to 20 kHz.
6. Normalise with a fixed reference level (5.5) so silence reads near zero and loud audio fills the display, preserving amplitude dynamics across the song.

All scratch buffers (`buf`, `mag_static`, `hanningWindow`) are `static` locals — heap-allocated once on the first call, reused every subsequent frame.

## Function
### `std::vector<float> FFTAnalyzer::compute(const std::vector<float>& samples, int centerSample, int fftSize, int numBars, int sampleRate)`
Returns a vector of `numBars` normalised magnitudes in `[0, 1]`, bass on the left and treble on the right. `fftSize` must be a power of 2.

---

# Visualizer
## Description
Renders a frequency bar display onto a `Screen`. Supports two modes: **live** (accepts a pre-computed intensity vector) and **BMP** (reads intensity columns from a pre-loaded `Spectrogram`). Bars are coloured with a blue → cyan → green → yellow → red gradient keyed to intensity.

## Methods
### `Visualizer(int screenW, int screenH, int numBars = 64)`
Constructs a visualizer for the given screen dimensions and bar count.

### `bool load(const std::string& filename)`
Loads a BMP spectrogram for frame-by-frame playback mode.

### `void drawFrame(Screen& screen, int frameIndex, bool normalizePerFrame = true)`
Draws one column of the loaded BMP spectrogram as bars.

### `void drawLive(Screen& screen, const std::vector<float>& intensities)`
Draws bars directly from a pre-computed intensity vector. Used by the real-time FFT path; does not require a loaded BMP.

### `int frameCount() const`
Returns the number of frames in the loaded BMP spectrogram.

---

# VisualizerElement
## Description
`GUIElement` subclass that wraps `Visualizer` and connects it to `SoundPlayer` and `FFTAnalyzer`. Activated by a `LAUNCH_VISUALIZER` event. If `SoundPlayer::getSamples()` is non-empty at that point, enters **live FFT mode**; otherwise falls back to BMP spectrogram playback.

Frame rate is controlled by the main loop's 30 fps gate (`FRAME_MS = 33 ms` in `main.cpp`); `VisualizerElement::Draw` draws unconditionally every time it is called.

## Live FFT mode (`liveMode = true`)
Each frame:
1. Reads `SoundPlayer::getCurrentSampleOffset()` for exact playback position.
2. Calls `FFTAnalyzer::compute()` on that window.
3. Calls `Visualizer::drawLive()` with the result.

## BMP mode (`liveMode = false`)
Advances `frame` by one each draw call and renders the corresponding spectrogram column via `Visualizer::drawFrame()`.

## Key event handling
| Key | Effect |
|-----|--------|
| ESC | Deactivates visualizer, stops audio, shows main menu |
| P | Pause / resume frame advancement (BMP mode only) |
| SPACE | Toggle color / greyscale BMP file (BMP mode only) |
