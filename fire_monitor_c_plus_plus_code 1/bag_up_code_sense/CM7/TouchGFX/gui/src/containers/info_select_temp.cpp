#include <gui/containers/info_select_temp.hpp>

info_select_temp::info_select_temp()
{

}

void info_select_temp::initialize()
{
    info_select_tempBase::initialize();
}

void info_select_temp::updateStringTemp(int temperature, int humidity)
{
	Unicode::snprintf(texTArea1Buffer, TEXTAREA1_SIZE,"T:%d,H:%d",temperature, humidity);
	texTArea1.invalidate();
}
