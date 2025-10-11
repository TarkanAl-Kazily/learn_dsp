
BUILD_DIR := build

APP_NAME := OscillatorConsoleAppExample

CLANG_TIDY_PARAMETERS_FILE := clang_tidy_params

CLANG_FORMAT_FILE := ../.clang-format

.PHONY: all clean cmake ninja compile_commands tidy

all: ninja compile_commands

${BUILD_DIR}:
	mkdir -p ${BUILD_DIR}

cmake: ${BUILD_DIR}
	cmake -B ${BUILD_DIR}/ -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=y

ninja: cmake
	ninja -C ${BUILD_DIR}/
	cp ${BUILD_DIR}/${APP_NAME}_artefacts/${APP_NAME} ${BUILD_DIR}

compile_commands: cmake
	cp ${BUILD_DIR}/compile_commands.json .

clean:
	rm -rf ${BUILD_DIR}
	rm compile_commands.json

tidy: compile_commands
	run-clang-tidy -p ${BUILD_DIR} -fix *.cpp *.h
	clang-format -style=file *.cpp *.h -i
