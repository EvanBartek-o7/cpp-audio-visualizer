test:
	g++ tests.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3

vec3Test: 
	g++ vec3Tests.cpp -o vec3Tests
  
matrixTest:
	g++ matrixTests.cpp ./../Matrix.cpp -o matrixTests

clean:
	rm -f matrixTests vec3Tests tests *.o *.out a.out
