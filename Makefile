SDL3_ROOT ?= $(HOME)/softEng/SDL/build

SRCS = main.cpp \
       Screen.cpp \
       GUIFile.cpp \
       EventQueue.cpp \
       SoundPlayer.cpp \
       Spectrogram.cpp \
       Visualizer.cpp \
       GUIElement/GUIElement.cpp \
       GUIElement/GUIElementFactory.cpp \
       GUIElement/Layout.cpp \
       GUIElement/Box.cpp \
       GUIElement/Line.cpp \
       GUIElement/Triangle.cpp \
       GUIElement/Point.cpp \
       GUIElement/Button.cpp \
       GUIElement/VisualizerElement.cpp

CXXFLAGS = -std=c++17 -Wall -I$(SDL3_ROOT)/include
LDFLAGS  = -L$(SDL3_ROOT)/lib -lSDL3

TARGET = main

all: $(TARGET)

$(TARGET): $(SRCS)
	g++ $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
