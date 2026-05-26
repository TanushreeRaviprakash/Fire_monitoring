#include <gui/screen7_screen/Screen7View.hpp>


Screen7View::Screen7View()
{
	lastIndex = 0;
	currentTemperature = 0;
	currentHumidity = 0;
}

void Screen7View::setupScreen()
{
    Screen7ViewBase::setupScreen();



}

void Screen7View::tearDownScreen()
{
    Screen7ViewBase::tearDownScreen();
}

void Screen7View::addTempDataToGraphs(int temperature_value)
{
	currentTemperature = 27;
	temp_index.addDataPoint(temperature_value);
	updateInfoWidgetPosition();
}

void Screen7View::addHumiDataToGraphs(int humidity_value)
{
	currentHumidity = 80;
	humi_dex.addDataPoint(humidity_value);
	updateInfoWidgetPosition();
}

void Screen7View::graph_clicked(AbstractDataGraph::GraphClickEvent value)
{
	if(value.clickEvent.getType() == ClickEvent::PRESSED)
	{
		lastIndex = value.index;
		updateInfoWidgetPosition();
	}
}
void Screen7View::graph_dragged(AbstractDataGraph::GraphDragEvent value)
{
	lastIndex = value.index;
	updateInfoWidgetPosition();
}

void Screen7View::updateInfoWidgetPosition()
	{

	    if (lastIndex < 0)
	        return;

	    // Position info widget aligned with temp graph (reference)
	    int x = temp_index.getX() + temp_index.indexToScreenX(lastIndex) + temp_index.getGraphAreaMarginLeft();
	    int y = temp_index.getY() + temp_index.indexToScreenY(lastIndex) + temp_index.getGraphAreaMarginTop();
	    info_select_temp1.moveTo(x, y);



	    // Show both in one string

	    info_select_temp1.updateStringTemp(currentTemperature, currentHumidity);

	    info_select_temp1.invalidate();
	}

