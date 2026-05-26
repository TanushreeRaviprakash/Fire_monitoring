#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

//    virtual void set_adc(int adc_value);

    virtual void set_flame (int flame_value);

    virtual void set_lpg (float lpg_value);

    virtual void set_co (float co_value);

    virtual void set_smoke (float smoke_value);

    virtual void set_temp(int temperature_value);

    virtual void set_hum(int humidity_value);

    virtual void set_time(uint8_t hours, uint8_t minutes);

    virtual void set_date(uint8_t date, uint8_t month, uint8_t year);

    virtual void Buzzer_yesbutton();

    virtual void Fire_yesclicked();

    virtual void Fire_noclicked();

    virtual void Buzzer_offclicked();

protected:

    bool popupActive = false;

};

#endif // SCREEN1VIEW_HPP
