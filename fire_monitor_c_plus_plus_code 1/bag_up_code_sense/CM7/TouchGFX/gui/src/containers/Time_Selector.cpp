#include <gui/containers/Time_Selector.hpp>

Time_Selector::Time_Selector()
{

}

void Time_Selector::initialize()
{
    Time_SelectorBase::initialize();
}

void Time_Selector::setElements(int16_t item)
{
	texTArea1.invalidate();
	Unicode::snprintf(texTArea1Buffer, TEXTAREA1_SIZE, "%d",item);
}
