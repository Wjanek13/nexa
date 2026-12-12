build:
	g++ -Wall -Wextra -O3 src/*.cpp -o build/nexa
clang:
	clang++ -Wall -Wextra -Werror -O3 src/*.cpp -o build/nexa
run:
	build/nexa test2.nx
clean:
	rm -f build/nexa
