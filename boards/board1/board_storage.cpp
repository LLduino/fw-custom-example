#include "pch.h"

#if !defined(EFI_BOOTLOADER) && (EFI_STORAGE_MFS == TRUE)

#include "hal_serial_nor.h"
#include "hal_mfs.h"

/* Konfigurasi Winbond W25Q16 / W25Q64 pada Dev Board STM32F407VET6 */
#define EFI_FLASH_SPI_CS_GPIO   GPIOA
#define EFI_FLASH_SPI_CS_PIN    15

#define EFI_FLASH_SPI_AF        5U
#define EFI_FLASH_SPI_SCK       Gpio::B3
#define EFI_FLASH_SPI_MISO      Gpio::B4
#define EFI_FLASH_SPI_MOSI      Gpio::B5
#define EFI_FLASH_SPID          SPID1

static NO_CACHE SNORDriver snor1;

static const SPIConfig spiCfg = {
    .circular = false,
    .slave = false,
    .data_cb = nullptr,
    .error_cb = nullptr,
    .ssport = EFI_FLASH_SPI_CS_GPIO,
    .sspad = EFI_FLASH_SPI_CS_PIN,
    .cr1 = SPI_CR1_BR_1 | SPI_CR1_CPOL | SPI_CR1_CPHA,
    .cr2 = 0
};

static const SNORConfig snorCfg = {
    .busp = &EFI_FLASH_SPID,
    .buscfg = &spiCfg
};

static const MFSConfig mfsCfg = {
    .flashp = (BaseFlash *)&snor1,
    .erased = 0xFFFFFFFFU,
    .bank_size = 64 * 1024U,
    .bank0_start = 0U,
    .bank0_sectors = 16U,
    .bank1_start = 16U,
    .bank1_sectors = 16U
};

const MFSConfig *boardGetMfsConfig() {
    return &mfsCfg;
}

void boardInitMfs() {
    palSetPadMode(EFI_FLASH_SPI_CS_GPIO, EFI_FLASH_SPI_CS_PIN, PAL_MODE_OUTPUT_PUSHPULL | PAL_STM32_OSPEED_HIGHEST);
    palSetPad(EFI_FLASH_SPI_CS_GPIO, EFI_FLASH_SPI_CS_PIN);

    efiSetPadMode("FLASH_SCK",  EFI_FLASH_SPI_SCK,  PAL_MODE_ALTERNATE(EFI_FLASH_SPI_AF) | PAL_STM32_OSPEED_HIGHEST);
    efiSetPadMode("FLASH_MISO", EFI_FLASH_SPI_MISO, PAL_MODE_ALTERNATE(EFI_FLASH_SPI_AF) | PAL_STM32_OSPEED_HIGHEST);
    efiSetPadMode("FLASH_MOSI", EFI_FLASH_SPI_MOSI, PAL_MODE_ALTERNATE(EFI_FLASH_SPI_AF) | PAL_STM32_OSPEED_HIGHEST);

    snorObjectInit(&snor1);
    snorStart(&snor1, &snorCfg);
}

#endif /* !EFI_BOOTLOADER && EFI_STORAGE_MFS */
