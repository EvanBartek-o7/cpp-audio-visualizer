test:
	g++ tests.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3

matrixTest:
	g++ matrixTests.cpp ./../Matrix.cpp -o matrixTests

clean:
	rm -f matrixTests tests *.o *.out a.out
