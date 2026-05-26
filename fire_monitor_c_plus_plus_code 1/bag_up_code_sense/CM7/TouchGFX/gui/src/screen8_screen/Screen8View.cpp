#include <gui/screen8_screen/Screen8View.hpp>

Screen8View::Screen8View()
{
	lastIndex = 0;
	currentLpg = 0;
	currentCo = 0;
	currentSmoke = 0;
}

void Screen8View::setupScreen()
{
    Screen8ViewBase::setupScreen();
}

void Screen8View::tearDownScreen()
{
    Screen8ViewBase::tearDownScreen();
}

void Screen8View::addLpgDataToGraphs(float lpg_value)
{
	int barValue = static_cast<int>(lpg_value + 0.5f);

	if (barValue < 0) barValue = 0;
	if (barValue > 100) barValue = 100;
	currentLpg = barValue;
	lpg_index.addDataPoint(barValue);
	updateInfoWidgetPosition();
}

void Screen8View::addCoDataToGraphs(float co_value)
{
    int barValue = static_cast<int>(co_value + 0.5f);

    if (barValue < 0) barValue = 0;
    if (barValue > 100) barValue = 100;

	currentCo = barValue;
	co_index.addDataPoint(barValue);
	updateInfoWidgetPosition();
}

void Screen8View::addSmokeDataToGraphs(float smoke_value)
{
    int barValue = static_cast<int>(smoke_value + 0.5f);

    if (barValue < 0) barValue = 0;
    if (barValue > 100) barValue = 100;

	currentSmoke = barValue;
	smoke_index.addDataPoint(barValue);
	updateInfoWidgetPosition();
}

void Screen8View::Click_graph(AbstractDataGraph::GraphClickEvent value)
{
	if(value.clickEvent.getType() == ClickEvent::PRESSED)
	{
		lastIndex = value.index;
		updateInfoWidgetPosition();
	}
}
void Screen8View::drag_graph(AbstractDataGraph::GraphDragEvent value)
{
	lastIndex = value.index;
	updateInfoWidgetPosition();
}

void Screen8View::updateInfoWidgetPosition()
	{

	    if (lastIndex < 0)
	        return;

	    // Position info widget aligned with temp graph (reference)
	    int x = lpg_index.getX() + lpg_index.indexToScreenX(lastIndex) + lpg_index.getGraphAreaMarginLeft();
	    int y = lpg_index.getY() + lpg_index.indexToScreenY(lastIndex) + lpg_index.getGraphAreaMarginTop();
	    info_select_smoke1.moveTo(x, y);



	    // Show both in one string

	    info_select_smoke1.updateStringSmoke(currentLpg, currentCo, currentSmoke);

	    info_select_smoke1.invalidate();
	}
