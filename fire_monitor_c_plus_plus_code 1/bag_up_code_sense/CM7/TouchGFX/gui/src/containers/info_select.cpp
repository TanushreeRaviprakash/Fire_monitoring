#include <gui/containers/info_select.hpp>

info_select::info_select()
{

}

void info_select::initialize()
{
    info_selectBase::initialize();
}

void info_select::updateString(int value)
{
	Unicode::snprintf(texTArea1Buffer,TEXTAREA1_SIZE,"%i",value);
	texTArea1.invalidate();
}
