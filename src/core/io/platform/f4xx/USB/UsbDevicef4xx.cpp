#include <core/io/platform/f4xx/USB/UsbDevicef4xx.hpp>

extern "C" {
#include "ux_dcd_stm32.h"
}

namespace core::rtos::usb {

UsbDevicef4xx::UsbDevicef4xx(const io::UsbOtg::UsbOtgInitConfig& initConfig, PCD_TypeDef* usbOtgDevice)
    : usbOtg(initConfig, usbOtgDevice) {}

void UsbDevicef4xx::deviceThreadEntry() {
    usbOtg.init(); //Usb Otg init

    PCD_HandleTypeDef usbInit = usbOtg.getUsbInit();
    PCD_TypeDef* usbOtgDevice = usbOtg.getUsbOtgDevice();

    HAL_PCDEx_SetRxFiFo(&usbInit, 0x200);
    HAL_PCDEx_SetTxFiFo(&usbInit, 0, 0x10);
    HAL_PCDEx_SetTxFiFo(&usbInit, 1, 0x10);
    HAL_PCDEx_SetTxFiFo(&usbInit, 2, 0x20);

    ux_dcd_stm32_initialize((ULONG) usbOtgDevice, (ULONG) &usbInit);

    /* Start the USB device */
    HAL_PCD_Start(&usbInit);
};

}

