#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include "main.h"
#include <gui/model/Model.hpp>

class ModelListener
{
public:
    ModelListener() : model(0) {}
    
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

//    virtual void set_adc (int adc_value) {};
    virtual void set_flame (int flame_value) {};
    virtual void set_lpg (float lpg_value) {};
    virtual void set_co (float co_value) {};
    virtual void set_smoke (float smoke_value) {};
    virtual void set_temp(int temperature_value) {};
    virtual void set_hum(int humidity_value) {};
    virtual void set_time(uint8_t hours, uint8_t minutes) {};
    virtual void set_date(uint8_t date, uint8_t month, uint8_t year) {};

    virtual void addSensorReading(
    		uint8_t date,   // date
			uint8_t month,   // month
			uint8_t year,   // year
			uint8_t hours,   // hours
			uint8_t minutes,   // minutes
			uint8_t flame,    // flame
			uint8_t temperature,   // temp
			uint8_t humidity,   // humidity
			float lpg, float co, float smoke
        ) {};



protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
