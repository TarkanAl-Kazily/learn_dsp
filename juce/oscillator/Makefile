
BUILD_DIR := build

APP_NAME := OscillatorConsoleAppExample

.PHONY: clean all cmake

all: cmake

${BUILD_DIR}:
	mkdir -p ${BUILD_DIR}

cmake: ${BUILD_DIR}
	cmake -B ${BUILD_DIR}/ -G Ninja
	ninja -C ${BUILD_DIR}/
	cp ${BUILD_DIR}/${APP_NAME}_artefacts/${APP_NAME} ${BUILD_DIR}

clean:
	rm -rf ${BUILD_DIR}
