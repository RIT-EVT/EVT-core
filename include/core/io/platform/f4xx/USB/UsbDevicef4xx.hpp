#ifndef CUI_USBDEVICEF4XX_HPP
#define CUI_USBDEVICEF4XX_HPP

#include "HALf4/stm32f4xx_hal.h"
#include "UsbOtgf4xx.hpp"
#include "core/io/USB/UsbDevice.hpp"
#include "core/io/USB/UsbDeviceClass.hpp"
#include "core/io/USB/UsbOtg.hpp"

namespace core::rtos::usb {

class UsbDevicef4xx : public UsbDevice {
public:
    UsbDevicef4xx(const io::UsbOtg::UsbOtgInitConfig& initConfig, PCD_TypeDef* usbOtgDevice);

private:
    void deviceThreadEntry() override;
    io::UsbOtgf4xx usbOtg;
};

}

#endif // CUI_USBDEVICEF4XX_HPP
