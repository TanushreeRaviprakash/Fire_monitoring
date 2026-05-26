#ifndef TIME_SCROLLER_HPP
#define TIME_SCROLLER_HPP

#include <gui_generated/containers/Time_ScrollerBase.hpp>

class Time_Scroller : public Time_ScrollerBase
{
public:
    Time_Scroller();
    virtual ~Time_Scroller() {}

    virtual void initialize();

    virtual void setElements(int16_t item);
protected:
};

#endif // TIME_SCROLLER_HPP
