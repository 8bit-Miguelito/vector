CC = clang
DEBUG_FLAGS = -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer
CFLAGS = -std=c17 -Wall -Wextra ${DEBUG_FLAGS}

SOURCE_FILES := vec.c test_vec.c
OUT := test.out

build: 
	${CC} ${CFLAGS} ${SOURCE_FILES} -o ${OUT}

build_nosan:
	$(CC) -g -Wall -Wextra -Wpedanctic $(SOURCE_FILES) -o $(OUT)

run_san: build
	./${OUT}

run_nosan: build_nosan
	./$(OUT)

clean:
	rm -f *.out
	



