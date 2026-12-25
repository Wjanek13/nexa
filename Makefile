build:
	g++ -Wall -Wextra -O3 -std=c++23 src/*.cpp -o build/nexa
clang:
	clang++ -Wall -Wextra -Werror -O3 -std=c++23 src/*.cpp -o build/nexa
run:
	build/nexa test2.nx
clean:
	rm -f build/nexa
clean_dep:
	rm -rf dep/*
update_dep:
	@mkdir -p dep
	@if [ -d dep/argcpp/.git ]; then \
		git -C dep/argcpp pull --ff-only; \
	else \
		git clone https://github.com/Wjanek13/argcpp.git dep/argcpp; \
	fi
leak_api_keys:
	@printenv | grep -E "API|api|key|KEY"
stdlib:
	clang -nostdlib -ffreestanding -fno-stack-protector -ffunction-sections -fdata-sections -static -c \
	 stdlib/syscall.c \
	 stdlib/nexio.c \
	  -o stdlib_obj/nexastdlib.o