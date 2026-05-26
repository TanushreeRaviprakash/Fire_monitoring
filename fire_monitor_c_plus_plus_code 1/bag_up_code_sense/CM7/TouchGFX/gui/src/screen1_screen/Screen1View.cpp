#include <gui/screen1_screen/Screen1View.hpp>
extern uint8_t time_date_buffer[40];


extern Model model;

Screen1View::Screen1View()
{

}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

//void Screen1View::set_adc(int adc_value)
//{
//	Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "%d", adc_value);
//	textArea2.invalidate();
//}

void Screen1View::set_flame(int flame_value)
{
	 Unicode::snprintf(textArea6Buffer, TEXTAREA6_SIZE, "%d",flame_value);
	 Flame_Bar.setValue(flame_value);




	 if (flame_value < 25)
	 {
		 Fire_Off.setVisible(true);
		 Fire_Half.setVisible(false);
		 Fire_Full.setVisible(false);
		 Flame_Bar.setColor(touchgfx::Color::getColorFromRGB(0, 200, 0));//green
	 }
	 else if (flame_value >= 25 && flame_value < 75)
	 {
		 Fire_Off.setVisible(false);
		 Fire_Half.setVisible(true);
		 Fire_Full.setVisible(false);
		 Flame_Bar.setColor(touchgfx::Color::getColorFromRGB(255, 200, 0));//yellow
	 }
	 else
	 {
		 Fire_Off.setVisible(false);
		 Fire_Half.setVisible(false);
		 Fire_Full.setVisible(true);
		 Flame_Bar.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));//red
	 }

	 if(flame_value >= 25 && !popupActive)
	 {
		 popupActive = true;
		 Fire_PopUp.setVisible(true);
		 Warning.setVisible(true);
		 textArea2.setVisible(true);
		 Yes_firebutton.setVisible(true);
		 No_firebutton.setVisible(true);
		 BuzzerOff.setVisible(true);
		 Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "%d",flame_value);
		 textArea2.invalidate();

		 Fire_PopUp.invalidate();
		 Warning.invalidate();
		 textArea2.invalidate();
		 Yes_firebutton.invalidate();
		 No_firebutton.invalidate();
		 BuzzerOff.invalidate();
	 }
	 else if (flame_value <= 25 &&!popupActive)
	 {
		 Fire_PopUp.setVisible(false);
		 Warning.setVisible(false);
		 textArea2.setVisible(false);
		 Yes_firebutton.setVisible(false);
		 No_firebutton.setVisible(false);

		 Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "%d",flame_value);

		 Fire_PopUp.invalidate();
		 Warning.invalidate();
		 textArea2.invalidate();
		 Yes_firebutton.invalidate();
		 No_firebutton.invalidate();

	 }
	 else
	 {

	 }
	// animatedImage2.invalidate();
    Fire_Off.invalidate();
    Fire_Half.invalidate();
    Fire_Full.invalidate();
	textArea6.invalidate();
	Flame_Bar.invalidate();
}

void Screen1View:: Buzzer_yesbutton()
{
	time_date_buffer[6] = 0x01;
}

void Screen1View:: Fire_yesclicked()
{

}
void Screen1View::Fire_noclicked()
{
	popupActive = false;

}

void Screen1View::Buzzer_offclicked()
{
	time_date_buffer[6] = 0x01;
}
void Screen1View::set_lpg(float lpg_value)
{
	Unicode::snprintfFloat(LPG_ValueBuffer, LPG_VALUE_SIZE, "%.3f", lpg_value);

    int barValue = static_cast<int>(lpg_value + 0.5f);

    if (barValue < 0) barValue = 0;
    if (barValue > 50) barValue = 50;

    if(barValue < 10)
    {
    	LPG_Bar.setColor(touchgfx::Color::getColorFromRGB(0, 200, 0));
    }
    else if (barValue > 10 && barValue <25 )
    {
    	LPG_Bar.setColor(touchgfx::Color::getColorFromRGB(255, 200, 0));
    }
    else
    {
    	LPG_Bar.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
    }

    LPG_Bar.setValue(barValue);
    LPG_Bar.invalidate();
    LPG_Value.invalidate();
}

void Screen1View::set_co(float co_value)
{
	Unicode::snprintfFloat(CO_ValueBuffer, CO_VALUE_SIZE, "%.3f", co_value);

    int barValue = static_cast<int>(co_value + 0.5f);

    if (barValue < 0) barValue = 0;
    if (barValue > 50) barValue = 50;

    if(barValue < 10)
    {
    	CO_Bar.setColor(touchgfx::Color::getColorFromRGB(0, 200, 0));
    }
    else if (barValue > 10 && barValue <25 )
    {
    	CO_Bar.setColor(touchgfx::Color::getColorFromRGB(255, 200, 0));
    }
    else
    {
    	CO_Bar.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
    }

    CO_Bar.setValue(barValue);
    CO_Bar.invalidate();
    CO_Value.invalidate();
}

void Screen1View::set_smoke(float smoke_value)
{
	Unicode::snprintfFloat(Smoke_ValueBuffer, SMOKE_VALUE_SIZE, "%.3f", smoke_value);

    int barValue = static_cast<int>(smoke_value + 0.5f);

    if (barValue < 0) barValue = 0;
    if (barValue > 50) barValue = 50;

    if(barValue < 10)
    {
    	Smoke_bar.setColor(touchgfx::Color::getColorFromRGB(0, 200, 0));
    }
    else if (barValue > 10 && barValue <25 )
    {
    	Smoke_bar.setColor(touchgfx::Color::getColorFromRGB(255, 200, 0));
    }
    else
    {
    	Smoke_bar.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));
    }

    Smoke_bar.setValue(barValue);
    Smoke_bar.invalidate();
    Smoke_Value.invalidate();
}

void Screen1View::set_temp(int temperature_value)
{
	Unicode::snprintf(Temp_value_text_areaBuffer, TEMP_VALUE_TEXT_AREA_SIZE, "%d", temperature_value);
	Temp_value_text_area.invalidate();
}

void Screen1View::set_hum(int humidity_value)
{
	Unicode::snprintf(textArea5Buffer, TEXTAREA5_SIZE, "%d", humidity_value);
	circleProgress1.setValue(humidity_value);

	textArea5.invalidate();
	circleProgress1.invalidate();
}

void Screen1View::set_time(uint8_t hours, uint8_t minutes)
{
	Unicode::snprintf(Time_valBuffer, TIME_VAL_SIZE, "%02d:%02d", hours, minutes);

	Time_val.invalidate();
}

void Screen1View::set_date(uint8_t date, uint8_t month, uint8_t year)
{
	Unicode::snprintf(Date_valBuffer, DATE_VAL_SIZE, "%02d:%02d:%02d", date, month, year);

	Date_val.invalidate();
}
