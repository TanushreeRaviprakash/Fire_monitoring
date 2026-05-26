#ifndef SCREEN4VIEW_HPP
#define SCREEN4VIEW_HPP

#include <gui_generated/screen4_screen/Screen4ViewBase.hpp>
#include <gui/screen4_screen/Screen4Presenter.hpp>

class Screen4View : public Screen4ViewBase
{
public:
    Screen4View();
    virtual ~Screen4View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void Set_YearUpdateItem(Time_Scroller& item, int16_t itemIndex);

    virtual void Set_YearUpdateCenterItem(Time_Selector& item, int16_t itemIndex);

    virtual void Set_MonthUpdateItem(Time_Scroller& item, int16_t itemIndex);

    virtual void Set_MonthUpdateCenterItem(Time_Selector& item, int16_t itemIndex);

    virtual void Set_DateUpdateItem(Time_Scroller& item, int16_t itemIndex);

    virtual void Set_DateUpdateCenterItem(Time_Selector& item, int16_t itemIndex);

    virtual void Set_MinutesUpdateItem(Time_Scroller& item, int16_t itemIndex);

    virtual void Set_MinutesUpdateCenterItem(Time_Selector& item, int16_t itemIndex);

    virtual void Set_HoursUpdateItem(Time_Scroller& item, int16_t itemIndex);

    virtual void Set_HoursUpdateCenterItem(Time_Selector& item, int16_t itemIndex);

    virtual void YesClicked();

    virtual void NoClicked();


protected:
    Callback<Screen4View, int16_t>Set_HoursAnimateToCallback;
    void Set_HoursAnimateToHandler(int16_t item);

    Callback<Screen4View, int16_t>Set_MinutesAnimateToCallback;
    void Set_MinutesAnimateToHandler(int16_t item);

    Callback<Screen4View, int16_t>Set_DateAnimateToCallback;
    void Set_DateAnimateToHandler(int16_t item);

    Callback<Screen4View, int16_t>Set_MonthAnimateToCallback;
    void Set_MonthAnimateToHandler(int16_t item);

    Callback<Screen4View, int16_t>Set_YearAnimateToCallback;
    void Set_YearAnimateToHandler(int16_t item);

    int16_t selectedHour;
    int16_t selectedMinute;
    int16_t selectedDate;
    int16_t selectedMonth;
    int16_t selectedYear;

protected:
    ModelListener* modelListener;
    int tempHour, tempMinute, tempDate, tempMonth, tempYear;
    int finalHour, finalMinute, finalDate, finalMonth, finalYear;


};

#endif // SCREEN4VIEW_HPP
