#include <core/io/I2S.hpp>

#define CONCAT(a, b)       CONCAT_INNER(a, b)
#define CONCAT_INNER(a, b) a##b

#define I2S_CHECK(functionCall)                        \
    I2SStatus CONCAT(status, __LINE__) = functionCall; \
    if (CONCAT(status, __LINE__) != I2SStatus::OK)     \
    return CONCAT(status, __LINE__)

namespace core::io {

I2S::I2S(GPIO* CSPins[], uint8_t pinLength, Pin wordSelectPin, Pin sckPin, Pin sdaPin, Pin masterClockPin)
    : wordSelectPin(wordSelectPin), sckPin(sckPin), sdaPin(sdaPin), masterClockPin(masterClockPin){

    if (pinLength >= MAX_PINS) {
        CSPinsLength = MAX_PINS;
    }
    for (int i = 0; i < CSPinsLength; i++) {
        this->CSPins[i] = CSPins[i];
    }
}

I2S::I2SStatus I2S::read(uint8_t* bytes, uint8_t length) {
    for (int i = 0; i < length; i++) {
        I2S_CHECK(read(&bytes[i]));
    }

    return I2SStatus::OK;
}

}