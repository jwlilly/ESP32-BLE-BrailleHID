#ifndef ESP32_BRAILLE_DEVICE_H
#define ESP32_BRAILLE_DEVICE_H

#include "NimBLECharacteristic.h"
#include <BrailleConfiguration.h>
#include <BaseCompositeDevice.h>
#include <Callback.h>
#include <mutex>

#define BRAILLE_DOT_1 (1 << 0)
#define BRAILLE_DOT_2 (1 << 1)
#define BRAILLE_DOT_3 (1 << 2)
#define BRAILLE_DOT_4 (1 << 3)
#define BRAILLE_DOT_5 (1 << 4)
#define BRAILLE_DOT_6 (1 << 5)
#define BRAILLE_DOT_7 (1 << 6)
#define BRAILLE_DOT_8 (1 << 7)
#define BRAILLE_SPACE (1 << 8)
#define BRAILLE_JOYSTICK_CENTER (1 << 9)
#define BRAILLE_JOYSTICK_UP     (1 << 10)
#define BRAILLE_JOYSTICK_DOWN   (1 << 11)
#define BRAILLE_JOYSTICK_LEFT   (1 << 12)
#define BRAILLE_JOYSTICK_RIGHT  (1 << 13)

// Forwards 
class BrailleDevice;

struct BrailleInputReport {
    uint8_t data[2] = {0};
};

class BrailleCallbacks : public NimBLECharacteristicCallbacks {
public:
    BrailleCallbacks(BrailleDevice* device);

    void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override;
    void onRead(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override;
    void onStatus(NimBLECharacteristic* pCharacteristic, int code) override;
    void onSubscribe(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo, uint16_t subValue) override;

private:
BrailleDevice* _device;
};


class BrailleDevice : public BaseCompositeDevice {
private:
    BrailleConfiguration _config;
    NimBLECharacteristic* _input;
    NimBLECharacteristic* _output;

    BrailleInputReport _inputReport;
    BrailleCallbacks* _callbacks;

public:
    BrailleDevice();
    BrailleDevice(const BrailleConfiguration& config);
    ~BrailleDevice();
    
    void init(NimBLEHIDDevice* hid) override;
    const BaseCompositeDeviceConfiguration* getDeviceConfig() const override;

    void press(uint16_t buttons);
    void release(uint16_t buttons);
    void sendBrailleReport(bool defer = false);

private:
    void sendBrailleReportImpl();

    // Threading
    std::mutex _mutex;
};

#endif