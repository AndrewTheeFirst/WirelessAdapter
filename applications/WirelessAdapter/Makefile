APPS_DIR 			:= /workspace/applications
BUILD_DIR 			:= /workspace/build
BOARD 				:= esp32s3_devkitc/esp32s3/procpu
APP   				:= WirelessAdapter

PRISTINE ?= TRUE
UNIT ?= TX

WEST_BUILD_ARGS		:= \
	${APPS_DIR}/${APP} \
	--board ${BOARD} \
	--build-dir ${BUILD_DIR}

CMAKE_BUILD_ARGS 	:= 

ifeq (${PRISTINE},TRUE)
	WEST_BUILD_ARGS += --pristine
endif

ifeq (${UNIT},TX)
	CMAKE_BUILD_ARGS += -DTX=1
else ifeq (${UNIT},RX)
	CMAKE_BUILD_ARGS += -DRX=1
endif

.PHONY: tx rx build clean 

tx:
	${MAKE} build UNIT=TX
rx:
	${MAKE} build UNIT=RX

build:
	west build ${WEST_BUILD_ARGS} -- ${CMAKE_BUILD_ARGS}

clean:
	rm -rf ${BUILD_DIR}