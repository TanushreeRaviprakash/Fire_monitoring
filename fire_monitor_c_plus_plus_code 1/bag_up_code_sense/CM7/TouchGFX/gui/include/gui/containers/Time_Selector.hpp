#ifndef TIME_SELECTOR_HPP
#define TIME_SELECTOR_HPP

#include <gui_generated/containers/Time_SelectorBase.hpp>

class Time_Selector : public Time_SelectorBase
{
public:
    Time_Selector();
    virtual ~Time_Selector() {}

    virtual void initialize();

    virtual void setElements(int16_t item);
protected:
};

#endif // TIME_SELECTOR_HPP
