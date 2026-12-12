ifneq ($(PROJECT_CPU),simulator)
BOARDCPPSRC += \
	$(BOARD_DIR)/board_configuration.cpp \
	$(BOARD_DIR)/board_storage.cpp \

DDEFS += -DMIN_FLASH_SIZE=512
endif
