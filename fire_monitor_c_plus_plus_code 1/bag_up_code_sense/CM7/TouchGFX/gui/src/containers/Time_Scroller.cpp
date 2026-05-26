#include <gui/containers/Time_Scroller.hpp>

Time_Scroller::Time_Scroller()
{

}

void Time_Scroller::initialize()
{
    Time_ScrollerBase::initialize();
}

void Time_Scroller::setElements(int16_t item)
{
	Hour_Select.invalidate();
	Unicode::snprintf(Hour_SelectBuffer, HOUR_SELECT_SIZE, "%d",item);
}
