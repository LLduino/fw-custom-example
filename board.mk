include $(BOARD_DIR)/firmware/firmware.mk


BOARDINC += $(BOARD_DIR)/generated/controllers/generated

# defines SHORT_BOARD_NAME
include $(BOARD_DIR)/meta-info.env

# this would save some flash while being unable to update WBO controller firmware
DDEFS += -DEFI_WIDEBAND_FIRMWARE_UPDATE=FALSE

# assign critical LED to a non-existent pin if you do not have it on your board
# good old PD14 is still the default value
# DDEFS += -DLED_CRITICAL_ERROR_BRAIN_PIN=Gpio::I15

# EGT chip
#un-comment to enable
#DDEFS += -DEFI_MAX_31855=TRUE

#see main repo for details on this any many other optional subsystems. We have too many, one has to choose what fits into his choice of stm32
#DDEFS += -DEFI_ONBOARD_MEMS=TRUE

# 1. Tukar memori chip kepada STM32F407VET6 (512KB Flash)
LDSCRIPT = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/ld/STM32F407xE.ld

# 2. Matikan simpanan internal flash (sektor 1024KB) dan guna Winbond SPI Flash
DDEFS += -DEFI_STORAGE_INT_FLASH=FALSE
DDEFS += -DEFI_STORAGE_MFS=TRUE

# 3. Kecilkan saiz kod supaya muat dalam 512KB
DDEFS += -DEFI_LUA=FALSE
DDEFS += -DEFI_LCD=FALSE
DDEFS += -DEFI_FILE_LOGGING=FALSE
DDEFS += -DBOARD_TLE8888_COUNT=0
DDEFS += -DBOARD_MC33816_COUNT=0
DDEFS += -DBOARD_DRV8860_COUNT=0
DDEFS += -DBOARD_TLE6240_COUNT=0
DDEFS += -DBOARD_L9779_COUNT=0

# Tetapkan had minimum saiz flash kepada 512KB untuk STM32F407VET6
DDEFS += -DMIN_FLASH_SIZE=512
