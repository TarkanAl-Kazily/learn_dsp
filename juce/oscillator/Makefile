
BUILD_DIR := build

APP_NAME := OscillatorConsoleAppExample

SOURCE_FILES = $(shell find src -type f -name "*.c*")
HEADER_FILES = $(shell find include -type f -name "*.h*")

.PHONY: all clean ninja tidy

all: ninja compile_commands.json

${BUILD_DIR}:
	mkdir -p ${BUILD_DIR}

cmake: CMakeLists.txt
	cmake -B ${BUILD_DIR}/ -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=y

ninja: cmake
	ninja -C ${BUILD_DIR}/
	cp ${BUILD_DIR}/${APP_NAME}_artefacts/${APP_NAME} ${BUILD_DIR}

compile_commands.json: cmake
	cp ${BUILD_DIR}/compile_commands.json .

clean:
	rm -rf ${BUILD_DIR}
	rm compile_commands.json

# Static analysis and lint command

CLANG_TIDY_OPTIONS := --verify-config --quiet -fix
CLANG_FORMAT_OPTIONS := -style=file -i

tidy: cmake
	clang-tidy ${CLANG_TIDY_OPTIONS} -p ${BUILD_DIR} ${SOURCE_FILES} ${HEADER_FILES}
	clang-format -style=file -i ${SOURCE_FILES} ${HEADER_FILES}
