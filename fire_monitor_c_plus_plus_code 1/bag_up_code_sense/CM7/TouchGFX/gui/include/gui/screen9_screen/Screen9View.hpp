#ifndef SCREEN9VIEW_HPP
#define SCREEN9VIEW_HPP

#include <gui_generated/screen9_screen/Screen9ViewBase.hpp>
#include <gui/screen9_screen/Screen9Presenter.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstring>

#define MAX_LOG_ENTRIES 10

struct SensorLog{
	uint8_t date;
	uint8_t month;
	uint8_t year;
	uint8_t hours;
	uint8_t minutes;
	uint8_t flame;
	uint8_t temp;
	uint8_t humidity;
	float lpg;
	float co;
	float smoke;
};

class Screen9View : public Screen9ViewBase
{
public:
    Screen9View();
    virtual ~Screen9View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();



//    void addSensorReading(uint8_t date, uint8_t month, uint8_t year,
//	                      uint8_t hours, uint8_t minutes,
//						  uint8_t flame,uint8_t temp, uint8_t humidity,
//						  float lpg, float co, float smoke
//                     	  );
//
//    void showQRCodeLog();

protected:

    Unicode::UnicodeChar qrUnicodeBuffer[30];
    SensorLog logBuffer[MAX_LOG_ENTRIES];
    int logIndex;
};

#endif // SCREEN9VIEW_HPP
