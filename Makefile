BUILD_DIR 			:= /workspace/build
APPS_DIR 			:= /workspace/applications
APP					?= 
SAMPLES_DIR			:= /workspace/extern/zephyr/samples
SAMPLE   			?= boards/espressif/espnow
BOARD 				?= esp32s3_devkitc/esp32s3/procpu
PRISTINE 			?= TRUE

ifeq (APP,)
	TARGET := ${APPS_DIR}/${APP}
else
	TARGET := ${SAMPLES_DIR}/${SAMPLE}
endif

WEST_BUILD_ARGS		:= \
	${TARGET} \
	--board ${BOARD} \
	--build-dir ${BUILD_DIR}

CMAKE_BUILD_ARGS 	:= 

ifeq (${PRISTINE},TRUE)
	WEST_BUILD_ARGS += --pristine
endif

.PHONY: build clean 

build:
	west build ${WEST_BUILD_ARGS} -- ${CMAKE_BUILD_ARGS}

clean:
	rm -rf ${BUILD_DIR}