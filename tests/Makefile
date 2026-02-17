test:
	g++ tests.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3

vec2Test: 
	g++ vec2Tests.cpp -o vec2Tests

vec3Test: 
	g++ vec3Tests.cpp -o vec3Tests
  
matrixTest:
	g++ matrixTests.cpp ./../Matrix.cpp -o matrixTests

clean:
	rm -f matrixTests tests *.o *.out a.out
	rm -f matrixTests vec2Tests tests *.o *.out a.out
	rm -f matrixTests vec3Tests tests *.o *.out a.out
