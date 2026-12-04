#ifndef CUI_USBDEVICECLASS_HPP
#define CUI_USBDEVICECLASS_HPP

#include <core/io/USB/UsbDevice.hpp>

namespace core::rtos::usb {

class UsbDeviceClass : public Initializable {
public:
    virtual ~UsbDeviceClass()  = default;

    UsbDeviceClass(UsbDevice& device);

private:
    UsbDevice& device;
};

}

#endif // CUI_USBDEVICECLASS_HPP