
BUILD_DIR := build

APP_NAME := OscillatorConsoleAppExample

CLANG_FORMAT_FILE := ../.clang-format

SOURCE_FILES = $(shell find src -type f -name "*.c*")
HEADER_FILES = $(shell find include -type f -name "*.h*")

CLANG_TIDY_CHECKS := bugprone-*,boost-*,portability-*,performance-*,modernize-*,google-*,cppcoreguidelines-*,clang-analyzer-*,-cppcoreguidelines-avoid-magic-numbers,-bugprone-easily-swappable-parameters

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

tidy: cmake
	run-clang-tidy -checks=${CLANG_TIDY_CHECKS} -p ${BUILD_DIR} -fix ${SOURCE_FILES} ${HEADER_FILES}
	clang-format -style=file -i ${SOURCE_FILES} ${HEADER_FILES}
