#ifndef AUDIO_DRIVER_I2S_HPP
#define AUDIO_DRIVER_I2S_HPP

#endif // AUDIO_DRIVER_I2S_HPP

#include <core/io/GPIO.hpp>

namespace core::io {
enum class Pin;

class I2S {
public:
    //TODO: Verify values
    enum class I2SStatus {
        TIMEOUT = 0,
        BUSY    = 1,
        ERROR   = 2,
        OK      = 3
    };

    //TODO: Verify values
    enum class I2SMode {
        I2S_MODE0 = 0x01,
        I2S_MODE1 = 0x02,
        I2S_MODE2 = 0x04,
        I2S_MODE3 = 0x08,
    };

    I2S(GPIO* CSPins[], uint8_t pinLength, Pin wordSelectPin, Pin sckPin, Pin sdaPin, Pin masterClockPin);

    virtual bool startTransmission(I2SStatus status) = 0;

    virtual bool endTransmission(uint8_t device) = 0;

    virtual I2S::I2SStatus write(uint8_t byte) = 0;

    virtual I2S::I2SStatus read(uint8_t* bytes) = 0;

    virtual I2S::I2SStatus read(uint8_t* bytes, uint8_t length);


private:
    Pin wordSelectPin;
    Pin sckPin;
    Pin sdaPin;
    Pin masterClockPin;


protected:
    static constexpr uint8_t MAX_PINS = 5;
    uint8_t CSPinsLength;
    GPIO* CSPins[MAX_PINS] = {};
};
};


}