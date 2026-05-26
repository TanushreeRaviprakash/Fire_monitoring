#include <gui/screen9_screen/Screen9View.hpp>
#include <gui/screen9_screen/Screen9Presenter.hpp>

Screen9Presenter::Screen9Presenter(Screen9View& v)
    : view(v)
{

}

void Screen9Presenter::activate()
{

}

void Screen9Presenter::deactivate()
{

}

//void Screen9Presenter::addSensorReading(uint8_t date, uint8_t month, uint8_t year,
//                                        uint8_t hours, uint8_t minutes,
//                                        uint8_t flame, uint8_t temp, uint8_t humidity,
//                                        float lpg, float co, float smoke)
//{
//    view.addSensorReading(date, month, year, hours, minutes,
//                          flame, temp, humidity, lpg, co, smoke);
//}
//void Screen9Presenter::updateSensorRead(uint8_t date, uint8_t month, uint8_t year,
//                                        uint8_t hours, uint8_t minutes,
//                                        uint8_t flame,uint8_t temp, uint8_t humidity,
//                                        float lpg, float co, float smoke
//                                        )
//{
//	view.addSensorReading(date, month, year,
//                          hours, minutes,
//                          flame, temp, humidity,
//                          lpg, co, smoke
//                          );
//	view.showQRCodeLog();
//}
