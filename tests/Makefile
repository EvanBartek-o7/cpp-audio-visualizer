test:
	g++ tests.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3

vec2Test: 
	g++ vec2Tests.cpp -o vec2Tests

vec3Test: 
	g++ vec3Tests.cpp -o vec3Tests
  
matrixTest:
	g++ matrixTests.cpp ./../Matrix.cpp -o matrixTests

screenTest:
	g++ screenTests.cpp ./../Screen.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT} -Wl,-rpath,${SDL3_ROOT} -lSDL3 -o screenTests
		
clean:
	rm -f matrixTests vec2Tests vec3Tests screenTests tests *.o *.out a.out
