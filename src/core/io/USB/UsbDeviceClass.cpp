#include <core/io/USB/UsbDeviceClass.hpp>

#include <core/io/USB/UsbDevice.hpp>

namespace core::rtos::usb {

UsbDeviceClass::UsbDeviceClass(UsbDevice& device) : Initializable((char*) "USB Device Class"), device(device) {}

} // namespace core::rtos