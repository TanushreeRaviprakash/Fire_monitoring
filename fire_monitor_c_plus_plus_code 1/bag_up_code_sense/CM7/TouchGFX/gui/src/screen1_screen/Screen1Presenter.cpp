#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{

}

void Screen1Presenter::activate()
{

}

void Screen1Presenter::deactivate()
{

}

//void Screen1Presenter::set_adc(int adc_value)
//{
//	view.set_adc (adc_value);
//}

void Screen1Presenter::set_flame(int flame_value)
{
	view.set_flame (flame_value);
}

void Screen1Presenter::set_lpg(float lpg_value)
{
    view.set_lpg(lpg_value);
}

void Screen1Presenter::set_co(float co_value)
{
    view.set_co(co_value);
}

void Screen1Presenter::set_smoke(float smoke_value)
{
    view.set_smoke(smoke_value);
}

void Screen1Presenter::set_temp(int temperature_value)
{
    view.set_temp(temperature_value);
}

void Screen1Presenter::set_hum(int humidity_value)
{
    view.set_hum(humidity_value);
}

void Screen1Presenter::set_time(uint8_t hours, uint8_t minutes)
{
    view.set_time(hours, minutes);
}

void Screen1Presenter::set_date(uint8_t date, uint8_t month, uint8_t year)
{
    view.set_date(date, month, year);
}


