#include <gui/screen9_screen/Screen9View.hpp>
#include <cstring>

extern "C"
{

	extern int counter;
	extern char receive_packet_buffer[40];
	extern uint8_t time_date_buffer[40];
}

Screen9View::Screen9View():logIndex(0)
{

}

void Screen9View::setupScreen()
{
    Screen9ViewBase::setupScreen();

//    History.convertStringToQRCode("Waiting for logs...");
//    History.invalidate();

    char buffer[100];

       int date = (int)receive_packet_buffer[20];
       int month = (int)receive_packet_buffer[19];
       int year = (int)receive_packet_buffer[21];
       int hours = (int)receive_packet_buffer[15];
       int minutes = (int)receive_packet_buffer[16];
       int flame = (int)receive_packet_buffer[0];
       int temp  = (int)receive_packet_buffer[13];
       int hum   = (int)receive_packet_buffer[14];

       float lpg, co, smoke;
       memcpy(&lpg,   &receive_packet_buffer[1], sizeof(float));
       memcpy(&co,    &receive_packet_buffer[5], sizeof(float));
       memcpy(&smoke, &receive_packet_buffer[9], sizeof(float));

       // Build message (make sure it's not too long for QR)
       sprintf(buffer, "D:%02d/%02d/%02d, T:%02d:%02d, F:%i, T:%i, H:%i, lpg:%.2f,co:%.2f,smoke:%.2f\n",
    		   date,month,year,hours,minutes,flame,temp, hum, lpg, co, smoke);

       History.convertStringToQRCode(buffer);



    // Redraw widget
    History.invalidate();
}

void Screen9View::tearDownScreen()
{
    Screen9ViewBase::tearDownScreen();
}

//void Screen9View::addSensorReading(uint8_t date, uint8_t month, uint8_t year,
//        						   uint8_t hours, uint8_t minutes,
//		                           uint8_t flame,uint8_t temp, uint8_t humidity,
//		                           float lpg, float co, float smoke
//   	                               )
//{
//    float Lpg, Co, Smoke;
//
//    memcpy(&lpg,   &receive_packet_buffer[1], sizeof(float));
//    memcpy(&co,    &receive_packet_buffer[5], sizeof(float));
//    memcpy(&smoke, &receive_packet_buffer[9], sizeof(float));
//	if(logIndex < MAX_LOG_ENTRIES)
//	{
//		logBuffer[logIndex].date =receive_packet_buffer[20];
//		logBuffer[logIndex].month =receive_packet_buffer[19];
//		logBuffer[logIndex].year =receive_packet_buffer[21];
//		logBuffer[logIndex].hours =receive_packet_buffer[15];
//		logBuffer[logIndex].minutes =receive_packet_buffer[16];
//		logBuffer[logIndex].flame =receive_packet_buffer[0];
//		logBuffer[logIndex].temp =receive_packet_buffer[13];
//		logBuffer[logIndex].humidity =receive_packet_buffer[14];
//		logBuffer[logIndex].lpg =Lpg;
//		logBuffer[logIndex].co =Co;
//		logBuffer[logIndex].smoke =Smoke;
//
//		logIndex++;
//	}
//
//		showQRCodeLog();
//}
//
//void Screen9View::showQRCodeLog()
//{
//	static char qrText[512];
//	strcpy(qrText, "Date,Time,flame,Temp,Humidity,LPG,CO,Smoke,\n");
//
//	for(int i=0;i<logIndex;i++)
//	{
//		char line[100];
//
//		snprintf(line,sizeof(line),"%02d/%02d/%02d, %02d:%02d, %i, %i, %i, %.2f,%.2f,%.2f\n",
//				logBuffer[i].date,
//				logBuffer[i].month,
//				logBuffer[i].year,
//				logBuffer[i].hours,
//				logBuffer[i].minutes,
//				logBuffer[i].flame,
//				logBuffer[i].temp,
//				logBuffer[i].humidity,
//				logBuffer[i].lpg,
//				logBuffer[i].co,
//				logBuffer[i].smoke
//				);
//
//		strcat(qrText, line);
//	}
//
//	History.convertStringToQRCode(qrText);
//	History.invalidate();
//}

//void Screen9View::addSensorReading(uint8_t date, uint8_t month, uint8_t year,
//                                   uint8_t hours, uint8_t minutes,
//                                   uint8_t flame, uint8_t temp, uint8_t humidity,
//                                   float lpg, float co, float smoke)
//{
//    if (logIndex < MAX_LOG_ENTRIES)
//    {
//        logBuffer[logIndex].date     = date;
//        logBuffer[logIndex].month    = month;
//        logBuffer[logIndex].year     = year;
//        logBuffer[logIndex].hours    = hours;
//        logBuffer[logIndex].minutes  = minutes;
//        logBuffer[logIndex].flame    = flame;
//        logBuffer[logIndex].temp     = temp;
//        logBuffer[logIndex].humidity = humidity;
//        logBuffer[logIndex].lpg      = lpg;
//        logBuffer[logIndex].co       = co;
//        logBuffer[logIndex].smoke    = smoke;
//
//        logIndex++;
//    }
//
//    showQRCodeLog();
//}
//
//void Screen9View::showQRCodeLog()
//{
//    static char qrText[128];
//    strcpy(qrText, "Date,Time,Flame,Temp,Humidity,LPG,CO,Smoke\n");
//
//    for (int i = 0; i < logIndex; i++)
//    {
//        char line[100];
//        snprintf(line, sizeof(line),
//                 "%02d/%02d/%02d,%02d:%02d,%d,%d,%d,%.2f,%.2f,%.2f\n",
//                 logBuffer[i].date,
//                 logBuffer[i].month,
//                 logBuffer[i].year,
//                 logBuffer[i].hours,
//                 logBuffer[i].minutes,
//                 logBuffer[i].flame,
//                 logBuffer[i].temp,
//                 logBuffer[i].humidity,
//                 logBuffer[i].lpg,
//                 logBuffer[i].co,
//                 logBuffer[i].smoke);
//
//        strcat(qrText, line);
//    }
//
//    // Finally update QR widget
//    History.convertStringToQRCode(qrText);
//    History.invalidate();
//}
