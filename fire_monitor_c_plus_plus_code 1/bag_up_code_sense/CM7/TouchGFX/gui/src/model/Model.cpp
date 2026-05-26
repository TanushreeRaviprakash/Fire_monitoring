#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>


#include "main.h"
#include <cstdio>
#include <cstring>
extern "C"
{

	extern int counter;
	extern char receive_packet_buffer[40];
	extern uint8_t time_date_buffer[40];
}

Model::Model() : modelListener(0)
{

}


void Model::tick()
{
//	modelListener->set_adc (counter);
	modelListener->set_flame (receive_packet_buffer[0]);

    float lpg, co, smoke;

    memcpy(&lpg,   &receive_packet_buffer[1], sizeof(float));
    memcpy(&co,    &receive_packet_buffer[5], sizeof(float));
    memcpy(&smoke, &receive_packet_buffer[9], sizeof(float));

	modelListener->set_lpg (lpg);
	modelListener->set_co (co);
	modelListener->set_smoke (smoke);
	modelListener->set_temp(receive_packet_buffer[13]);
	modelListener->set_hum(receive_packet_buffer[14]);
	modelListener->set_time(receive_packet_buffer[15], receive_packet_buffer[16]);
	modelListener->set_date(receive_packet_buffer[20], receive_packet_buffer[19], receive_packet_buffer[21]);

    modelListener->addSensorReading(
        receive_packet_buffer[20],   // date
        receive_packet_buffer[19],   // month
        receive_packet_buffer[21],   // year
        receive_packet_buffer[15],   // hours
        receive_packet_buffer[16],   // minutes
        receive_packet_buffer[0],    // flame
        receive_packet_buffer[13],   // temp
        receive_packet_buffer[14],   // humidity
        lpg, co, smoke
    );



}
