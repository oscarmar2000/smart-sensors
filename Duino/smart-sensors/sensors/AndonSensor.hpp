#pragma once

#include<array>

#include "../Configurator.hpp"
#include "../SensorImpl.hpp"


struct AndonConfig {
    int pinRed;
    int pinAmber;
    int pinGreen;
    int pinBlue;
};


//
// digital Port configurator/handler, based on AndonConfig info
//
class AndonPort : public Configurator<AndonPort, AndonConfig>
{
    std::array<int, 4> m_ports{};

  public:
    using InputType = std::array<bool, 4>;
    using OutputType = int;

    //constexpr
    void do_config(const AndonConfig cfg) {
        m_ports = {cfg.pinRed, cfg.pinAmber, cfg.pinGreen, cfg.pinBlue};
        for (const auto p : m_ports) {
            pinMode(p, INPUT);
        }
    }

    InputType read() {
        InputType inputs;
        int i = 0;
        for (const auto p : m_ports) {
            inputs[i] = (digitalRead(p) == HIGH);
			i++;
        }
        return inputs;
    }
};

//
// Processing/filtering class
//
class DefAndonProc
{
  public:
    AndonPort::OutputType calc(AndonPort::InputType in) {
        int i = 0;
		int res = -1;
		Serial.println("andon values");
        for (const auto val : in) {
            if (val) {
                res = i*10;
            }

			Serial.print(i);
			Serial.print(',');
			Serial.print(val);
			Serial.print('\n');

			i++;
        }
        return res;
    }
};

class AndonSensor : public SensorImpl<AndonSensor, AndonPort::OutputType,
  AndonConfig, AndonPort,
  DefAndonProc>
{
  public:
    constexpr AndonSensor(const AndonConfig dcfg = AndonConfig{0,1,2,3}) : SensorImpl(dcfg) {}
};
