#include <core/io/pin.hpp>
#include <core/io/platform/f4xx/GPIOf4xx.hpp>
#include <core/io/platform/f4xx/I2Sf4xx.hpp>
#include <core/utils/log.hpp>

namespace log = core::log;

namespace core::io {

void I2Sf4xx::togglePin(GPIO* pin) {
    switch (pin->readPin()) {
    case GPIO::State::HIGH:
        pin->writePin(GPIO::State::LOW);
        break;
    case GPIO::State::LOW:
        pin->writePin(GPIO::State::HIGH);
        break;
    }
}

I2Sf4xx::I2Sf4xx(GPIO* CSPins[], uint8_t pinLength, Pin wordSelectPin, Pin sckPin, Pin sdaPin, Pin masterClockPin) :
    wordSelectPin(wordSelectPin), sckPin(sckPin), sdaPin(sdaPin), masterClockPin(masterClockPin) {

}


bool I2Sf4xx::startTransmission(uint8_t device) {
    if (device < CSPinsLength) {
        togglePin(CSPins[device]);
        return true;
    }
    return false;
}
}