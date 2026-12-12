build:
	g++ -Wall -Wextra -O3 main.cpp -o nexa
run:
	./nexa test2.nx
clean:
	rm -f nexa
