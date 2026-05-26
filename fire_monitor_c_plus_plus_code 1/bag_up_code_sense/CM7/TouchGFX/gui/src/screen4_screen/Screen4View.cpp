#include <gui/model/ModelListener.hpp>
#include <gui/screen4_screen/Screen4View.hpp>
#include <cstdio>


extern uint8_t time_date_buffer[40];
extern char receive_packet_buffer[40];
extern int flag;

Screen4View::Screen4View():
Set_HoursAnimateToCallback(this,&Screen4View::Set_HoursAnimateToHandler),
Set_MinutesAnimateToCallback(this,&Screen4View::Set_MinutesAnimateToHandler),
Set_DateAnimateToCallback(this,&Screen4View::Set_DateAnimateToHandler),
Set_MonthAnimateToCallback(this,&Screen4View::Set_MonthAnimateToHandler),
Set_YearAnimateToCallback(this,&Screen4View::Set_YearAnimateToHandler)
{

}

void Screen4View::setupScreen()
{
    Screen4ViewBase::setupScreen();

    tempHour = receive_packet_buffer[15];
    tempMinute = receive_packet_buffer[16];

    tempDate = receive_packet_buffer[20];
    tempMonth = receive_packet_buffer[19];
    tempYear = receive_packet_buffer[21];



    Set_Hours.setAnimateToCallback(Set_HoursAnimateToCallback);
    Set_Minutes.setAnimateToCallback(Set_MinutesAnimateToCallback);
    Set_Date.setAnimateToCallback(Set_DateAnimateToCallback);
    Set_Month.setAnimateToCallback(Set_MonthAnimateToCallback);
    Set_Year.setAnimateToCallback(Set_YearAnimateToCallback);
}

void Screen4View::tearDownScreen()
{
    Screen4ViewBase::tearDownScreen();
}

void Screen4View::Set_YearUpdateItem(Time_Scroller& item, int16_t itemIndex)
{
    item.setElements(itemIndex);
}

void Screen4View::Set_YearUpdateCenterItem(Time_Selector& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
	tempYear = itemIndex - 1;
}

void Screen4View::Set_MonthUpdateItem(Time_Scroller& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
}

void Screen4View::Set_MonthUpdateCenterItem(Time_Selector& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
	tempMonth = itemIndex - 1;
}

void Screen4View::Set_DateUpdateItem(Time_Scroller& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
}

void Screen4View::Set_DateUpdateCenterItem(Time_Selector& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
	tempDate = itemIndex - 1;
}

void Screen4View::Set_MinutesUpdateItem(Time_Scroller& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
}

void Screen4View::Set_MinutesUpdateCenterItem(Time_Selector& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
	tempMinute = itemIndex - 1;
}

void Screen4View::Set_HoursUpdateItem(Time_Scroller& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
}

void Screen4View::Set_HoursUpdateCenterItem(Time_Selector& item, int16_t itemIndex)
{
	item.setElements(itemIndex);
	tempHour=itemIndex - 1;
}

void Screen4View::Set_HoursAnimateToHandler(int16_t item)
{
	selectedHour=item;
}

void Screen4View::Set_MinutesAnimateToHandler(int16_t item)
{
	selectedMinute=item;
}

void Screen4View::Set_DateAnimateToHandler(int16_t item)
{
	selectedDate=item;
}

void Screen4View::Set_MonthAnimateToHandler(int16_t item)
{
	selectedMonth=item;
}

void Screen4View::Set_YearAnimateToHandler(int16_t item)
{
	selectedYear=item;
}

void Screen4View::YesClicked()
{
//	if (flag ==  0x01){
//		flag =  0x00;
		time_date_buffer[0] = tempHour;
		time_date_buffer[1] = tempMinute;

		time_date_buffer[2] = tempDate;
		time_date_buffer[3] = tempMonth;
		time_date_buffer[4] =tempYear;
		time_date_buffer[5] = 0x01;

//	    if(time_data_buffer[5]==0x01){
//	    time_date_buffer[5]=receive_packet_buffer[22];
//	    }

}

//    modelListener->update_Time(finalHour, finalMinute);
//    modelListener->update_Date(finalDate, finalMonth, finalYear);


void Screen4View::NoClicked()
{
	time_date_buffer[5] = 0x00;
}



