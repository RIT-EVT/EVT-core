//
// Created by Branson Campbell on 11/30/26.
//

#ifndef AUDIO_DRIVER_I2SF4XX_HPP
#define AUDIO_DRIVER_I2SF4XX_HPP
#include <core/io/I2S.hpp>
#include <HALf4/stm32f4xx.h>

#endif // AUDIO_DRIVER_I2SF4XX_HPP
namespace core::io {

class I2Sf4xx : public I2S {
public:
    //Half Duplex
    I2Sf4xx(GPIO* CSPins[], uint8_t pinLength, Pin wordSelectPin, Pin sckPin, Pin sdaPin, Pin masterClockPin);

    // Full Duplex
    I2Sf4xx(GPIO* CSPins[], uint8_t pinLength, Pin wordSelectPin, Pin sckPin, Pin sdaPin, Pin masterClockPin, Pin extSdPin);

private:
    static void togglePin(GPIO* pin);

    I2S_HandleTypeDef halI2S = {};

    I2SStatus halToI2SStatus(HAL_StatusTypeDef halStatus);


};
}