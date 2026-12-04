#include <core/io/USB/UsbDeviceCDCACM.hpp>

#include "core/dev/Encoder.hpp"
#include "core/io/USB/ux_device_descriptors.hpp"
#include "core/io/types/CANMessage.hpp"
#include "ux_api.h"

namespace core::rtos::usb {

UsbDeviceCDCACM::UsbDeviceCDCACM(uint8_t readQueueMessageSize, uint8_t writeQueueMessageSize, UsbDevice& device)
    : UsbDeviceClass(device), device(device),
        connectionEventFlags(EventFlags((char *) "CDC ACM Connection Flag")),
        readQueue((char*) "USB Read Queue", readQueueMessageSize, READ_WRITE_QUEUE_SIZE),
        writeQueue((char*) "UQueueSB Write Queue", writeQueueMessageSize, READ_WRITE_QUEUE_SIZE),
        readThreadArgs({.messageQueue = &readQueue, .eventFlags = &connectionEventFlags, .messageSize = readQueueMessageSize, .device = this}),
        writeThreadArgs({.messageQueue = &writeQueue, .eventFlags = &connectionEventFlags, .messageSize = writeQueueMessageSize, .device = this}),
        readThread((char*) "Read Thread", readThreadEntryTrampoline, &readThreadArgs, READ_THREAD_STACK_SIZE, READ_THREAD_PRIORITY,
             READ_THREAD_PREEMPT_THRESHOLD, READ_THREAD_TIME_SLICE, READ_THREAD_AUTOSTART),
        writeThread((char*) "Write Thread", writeThreadEntryTrampoline, &writeThreadArgs, WRITE_THREAD_STACK_SIZE,
              WRITE_THREAD_PRIORITY, WRITE_THREAD_PREEMPT_THRESHOLD, WRITE_THREAD_TIME_SLICE,
              WRITE_THREAD_AUTOSTART) {}

TXError UsbDeviceCDCACM::init(BytePoolBase& pool) {
    TXError TXstatus = device.init(pool);
    if (TXstatus != TX_SUCCESS) {
        return TXstatus;
    }

    UX_SLAVE_CLASS_CDC_ACM_PARAMETER cdcAcmParameter;

    cdcAcmParameter.ux_slave_class_cdc_acm_instance_activate   = cdcAcmActivate;
    cdcAcmParameter.ux_slave_class_cdc_acm_instance_deactivate = cdcAcmDeactivate;
    cdcAcmParameter.ux_slave_class_cdc_acm_parameter_change    = cdcAcmParameterChange;

    callbackContext = {cdcAcmParameter, this};

    ULONG cdcAcmConfigurationNumber = USBD_Get_Configuration_Number(CLASS_TYPE_CDC_ACM, 0);
    ULONG cdcAcmInterfaceNumber     = USBD_Get_Interface_Number(CLASS_TYPE_CDC_ACM, 0);

    auto UXstatus = static_cast<UXError>(ux_device_stack_class_register(_ux_system_slave_class_cdc_acm_name,
                                                                           ux_device_class_cdc_acm_entry,
                                                                           cdcAcmConfigurationNumber,
                                                                           cdcAcmInterfaceNumber,
                                                                           &callbackContext.callbacks));
    if (UXstatus != UX_SUCCESS) {
        return toTXError(UXstatus);
    }

    Initializable* initializables[THREAD_COUNT + 1];

    initializables[0] = device.getDeviceThread();
    initializables[1] = &readThread;
    initializables[2] = &writeThread;

    return bulkInitialize(initializables, THREAD_COUNT + 1, pool);

}

TXError UsbDeviceCDCACM::read(void* destination, uint32_t waitOption) {
    return readQueue.receive(destination, waitOption);
}

TXError UsbDeviceCDCACM::write(void* destination, uint32_t waitOption) {
    return writeQueue.send(destination, waitOption);
}

static UsbDeviceCDCACM::CallbackContext* instanceToContext(void* cdc_acm_instance) {
    auto* cdc = static_cast<UX_SLAVE_CLASS_CDC_ACM*>(cdc_acm_instance);
    auto* classContainer =
        cdc->ux_slave_class_cdc_acm_interface->ux_slave_interface_class;
    return reinterpret_cast<UsbDeviceCDCACM::CallbackContext*>(
        classContainer->ux_slave_class_interface_parameter);
}

void UsbDeviceCDCACM::cdcAcmActivate(void* cdc_acm_instance) {
    auto* context = instanceToContext(cdc_acm_instance);

    context->owner->onActivate(cdc_acm_instance);
}

void UsbDeviceCDCACM::cdcAcmDeactivate(void* cdc_acm_instance) {
    auto* context = instanceToContext(cdc_acm_instance);

    context->owner->onDeactivate(cdc_acm_instance);
}

void UsbDeviceCDCACM::cdcAcmParameterChange(void* cdc_acm_instance) {
    auto* context = instanceToContext(cdc_acm_instance);

    context->owner->onParameterChange(cdc_acm_instance);
}

void UsbDeviceCDCACM::onActivate(void* cdc_acm_instance) {
    cdcAcmInstance = static_cast<UX_SLAVE_CLASS_CDC_ACM*> (cdc_acm_instance);
    connectionEventFlags.set(DEVICE_CONNECTION_MASK);
}

void UsbDeviceCDCACM::onDeactivate(void* cdc_acm_instance) {
    cdcAcmInstance = nullptr;
    connectionEventFlags.clear(DEVICE_CONNECTION_MASK);
}

void UsbDeviceCDCACM::onParameterChange(void* cdc_acm_instance) {
    cdcAcmInstance = static_cast<UX_SLAVE_CLASS_CDC_ACM*> (cdc_acm_instance);
    ULONG lineState;

    UINT status =
        ux_device_class_cdc_acm_ioctl(cdcAcmInstance, UX_SLAVE_CLASS_CDC_ACM_IOCTL_GET_LINE_STATE, &lineState);

    if (status & UX_SLAVE_CLASS_CDC_ACM_LINE_STATE_DTR) { //port is opened
        connectionEventFlags.set(DEVICE_CONNECTION_MASK);

    } else {
        connectionEventFlags.clear(DEVICE_CONNECTION_MASK);
    }
}

void UsbDeviceCDCACM::readThreadEntryTrampoline(ReadWriteThreadArgs* args) {
    args->device->readThreadEntry(args);
}

void UsbDeviceCDCACM::writeThreadEntryTrampoline(ReadWriteThreadArgs* args) {
    args->device->writeThreadEntry(args);
}


void UsbDeviceCDCACM::readThreadEntry(ReadWriteThreadArgs* args) {
    uint32_t flagOutput;
    ULONG actualDataLength;
    UCHAR message;

    while (true) {
        if (connectionEventFlags.get(DEVICE_CONNECTION_MASK, false, false, TXW_WAIT_FOREVER, &flagOutput)) {
            ux_device_class_cdc_acm_read(cdcAcmInstance, &message, args->messageSize ,&actualDataLength);
            args->messageQueue->send(&message, TXW_WAIT_FOREVER);
        }
    }
}

void UsbDeviceCDCACM::writeThreadEntry(ReadWriteThreadArgs* args) {
    uint32_t flagOutput;
    ULONG actualDataLength;
    UCHAR message;

    while (true) {
        if (connectionEventFlags.get(DEVICE_CONNECTION_MASK, false, false, TXW_WAIT_FOREVER, &flagOutput)) {
            args->messageQueue->receive(&message, TXW_WAIT_FOREVER);
            ux_device_class_cdc_acm_write(cdcAcmInstance, &message, args->messageSize ,&actualDataLength);
        }
    }
}

}