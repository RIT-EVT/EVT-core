#ifndef CUI_USBDEVICECDCACM_HPP
#define CUI_USBDEVICECDCACM_HPP

#include "UsbDevice.hpp"
#include "UsbDeviceClass.hpp"
#include "core/rtos/EventFlags.hpp"
#include "core/rtos/Queue.hpp"
#include "tx_port.h"
#include "ux_device_class_cdc_acm.h"

namespace core::rtos::usb {

constexpr uint32_t THREAD_COUNT = 2;

constexpr uint32_t READ_THREAD_STACK_SIZE = 1024;
constexpr uint32_t READ_THREAD_PRIORITY = 20;
constexpr uint32_t READ_THREAD_PREEMPT_THRESHOLD = 20;
constexpr uint32_t READ_THREAD_TIME_SLICE = TX_NO_TIME_SLICE;
constexpr uint32_t READ_THREAD_AUTOSTART = true;

constexpr uint32_t WRITE_THREAD_STACK_SIZE = 1024;
constexpr uint32_t WRITE_THREAD_PRIORITY = 20;
constexpr uint32_t WRITE_THREAD_PREEMPT_THRESHOLD = 20;
constexpr uint32_t WRITE_THREAD_TIME_SLICE = TX_NO_TIME_SLICE;
constexpr uint32_t WRITE_THREAD_AUTOSTART = true;

constexpr uint32_t READ_WRITE_QUEUE_SIZE = 64;

constexpr uint32_t DEVICE_CONNECTION_MASK = 0x01;

class UsbDeviceCDCACM : public UsbDeviceClass {

public:
    struct CallbackContext {
        UX_SLAVE_CLASS_CDC_ACM_PARAMETER callbacks;
        UsbDeviceCDCACM* owner;
    };

    struct ReadWriteThreadArgs {
        Queue* messageQueue;
        EventFlags* eventFlags;
        uint32_t messageSize;
        UsbDeviceCDCACM* device;
    };

    UsbDeviceCDCACM(uint8_t readQueueMessageSize, uint8_t writeQueueMessageSize, UsbDevice& device);

    TXError init(BytePoolBase& pool) override;

    TXError read(void* destination, uint32_t waitOption);

    TXError write(void* messagePointer, uint32_t waitOption);

private:
    UsbDevice& device;

    EventFlags connectionEventFlags;

    Queue readQueue;
    Queue writeQueue;

    ReadWriteThreadArgs readThreadArgs;
    ReadWriteThreadArgs writeThreadArgs;

    Thread<ReadWriteThreadArgs*> readThread;
    Thread<ReadWriteThreadArgs*> writeThread;

    CallbackContext callbackContext;
    UX_SLAVE_CLASS_CDC_ACM* cdcAcmInstance;

    static void cdcAcmActivate(void *cdc_acm_instance);
    static void cdcAcmDeactivate(void *cdc_acm_instance);
    static void cdcAcmParameterChange(void *cdc_acm_instance);

    void onActivate(void *cdc_acm_instance);
    void onDeactivate(void *cdc_acm_instance);
    void onParameterChange(void *cdc_acm_instance);

    static VOID readThreadEntryTrampoline(ReadWriteThreadArgs* args);
    static VOID writeThreadEntryTrampoline(ReadWriteThreadArgs* args);

    void readThreadEntry(ReadWriteThreadArgs* args);
    void writeThreadEntry(ReadWriteThreadArgs* args);
};

}

#endif // CUI_USBDEVICECDCACM_HPP

