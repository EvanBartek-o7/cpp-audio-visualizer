CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -I.
LDFLAGS = -lSDL3

TARGET = visualizer

SOURCES = main.cpp \
          Screen.cpp \
          Spectrogram.cpp \
          Visualizer.cpp \
          GUIElement/GUIElement.cpp \
          GUIElement/GUIElementFactory.cpp \
          GUIElement/Box.cpp \
          GUIElement/Line.cpp \
          GUIElement/Triangle.cpp \
          GUIElement/Point.cpp \
          GUIElement/Layout.cpp

OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $^ -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean