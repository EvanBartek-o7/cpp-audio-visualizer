SDL3_ROOT ?= $(HOME)/softEng/SDL/build
VIZ_SRCS = ./../GUIElement/VisualizerElement.cpp ./../Visualizer.cpp ./../Spectrogram.cpp ./../SoundPlayer.cpp

all: guiFileTest guiElementTest lineTest test boxTests triangleTest guiElementFactoryTest layoutTest buttonTest visualizerElementTest

test:
	g++ tests.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o loadSDL
	./loadSDL

vec2Test: 
	g++ vec2Tests.cpp -o vec2Tests

vec3Test: 
	g++ vec3Tests.cpp -o vec3Tests
  
matrixTest:
	g++ matrixTests.cpp ./../Matrix.cpp -o matrixTests

screenTest:
	g++ screenTests.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT} -Wl,-rpath,${SDL3_ROOT} -lSDL3 -o screenTests
		
guiFileTest:
	g++ GUIFileTests.cpp ./../GUIFile.cpp ./../GUIElement/GUIElementFactory.cpp ./../GUIElement/Box.cpp ./../GUIElement/Line.cpp ./../GUIElement/Triangle.cpp ./../GUIElement/Point.cpp ./../GUIElement/Button.cpp ./../GUIElement/Layout.cpp ./../GUIElement/GUIElement.cpp ./../EventQueue.cpp ./../Screen.cpp $(VIZ_SRCS) -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o guiFileTests
# 	redirecting the class errors to null just for the tests bc they should be happening.
	./guiFileTests 2>/dev/null

guiElementTest:
	g++ GUIElementTests.cpp ./../GUIElement/GUIElement.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o guiElementTests
	./guiElementTests 2>/dev/null

lineTest:
	g++ lineTests.cpp ./../GUIElement/Line.cpp ./../GUIElement/GUIElement.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o lineTests
	./lineTests 2>/dev/null
	
boxTests:
	g++ boxTests.cpp ./../GUIElement/Box.cpp ./../GUIElement/GUIElement.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o boxTests
	./boxTests 2>/dev/null

lineTestVisual:
	g++ lineTestVisual.cpp ./../GUIElement/Line.cpp ./../GUIElement/GUIElement.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o lineTestVisual

triangleTest:
	g++ triangleTests.cpp ./../GUIElement/Triangle.cpp ./../GUIElement/GUIElement.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o triangleTests
	./triangleTests

guiElementFactoryTest:
	g++ GUIElementFactoryTests.cpp ./../GUIElement/GUIElementFactory.cpp ./../GUIElement/Layout.cpp ./../GUIElement/Box.cpp ./../GUIElement/Line.cpp ./../GUIElement/Triangle.cpp ./../GUIElement/Point.cpp ./../GUIElement/Button.cpp ./../GUIElement/GUIElement.cpp ./../EventQueue.cpp ./../Screen.cpp $(VIZ_SRCS) -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o guiElementFactoryTest
	./guiElementFactoryTest 2>/dev/null

layoutTest:
	g++ layoutTests.cpp ./../GUIElement/Layout.cpp ./../GUIElement/GUIElementFactory.cpp ./../GUIElement/Box.cpp ./../GUIElement/Line.cpp ./../GUIElement/Triangle.cpp ./../GUIElement/Point.cpp ./../GUIElement/Button.cpp ./../GUIElement/GUIElement.cpp ./../EventQueue.cpp ./../Screen.cpp $(VIZ_SRCS) -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o layoutTests
	./layoutTests 2>/dev/null

visualizerElementTest:
	g++ visualizerElementTests.cpp ./../GUIElement/VisualizerElement.cpp ./../GUIElement/GUIElement.cpp ./../Visualizer.cpp ./../Spectrogram.cpp ./../SoundPlayer.cpp ./../EventQueue.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o visualizerElementTests
	./visualizerElementTests 2>/dev/null

buttonTest:
	g++ buttonTests.cpp ./../GUIElement/Button.cpp ./../GUIElement/GUIElement.cpp ./../EventQueue.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o buttonTests
	./buttonTests 2>/dev/null

layoutVisualTest:
	g++ layoutVisualTest.cpp ./../GUIElement/Layout.cpp ./../GUIElement/GUIElementFactory.cpp ./../GUIElement/Box.cpp ./../GUIElement/Line.cpp ./../GUIElement/Triangle.cpp ./../GUIElement/GUIElement.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o layoutVisualTest


clean:
	rm -f matrixTests vec2Tests vec3Tests screenTests tests *.o *.out a.out guiFileTests guiElementTests lineTestVisual boxTests lineTests loadSDL triangleTests guiElementFactoryTest layoutTests layoutVisualTest buttonTests visualizerElementTests
