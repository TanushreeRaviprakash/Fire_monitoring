#include <gui/screen6_screen/Screen6View.hpp>

#define FLAME_HISTORY_SIZE 500

// buffer to store flame values
static int16_t flameHistory[FLAME_HISTORY_SIZE];
static int flameWriteIndex = 0;
static int flameCount = 0;

static bool showPresent = true;   // true = present mode, false = past mode

Screen6View::Screen6View()
{
	lastIndex = 0;
}

void Screen6View::setupScreen()
{
    Screen6ViewBase::setupScreen();

    // clear history
    flameWriteIndex = 0;
    flameCount = 0;
    showPresent = true;
}

void Screen6View::tearDownScreen()
{
    Screen6ViewBase::tearDownScreen();
}

//void Screen6View::addDataToGraphs(int flame_value)
//{
//
//    flameHistory[flameWriteIndex] = flame_value;
//    flameWriteIndex = (flameWriteIndex + 1) % FLAME_HISTORY_SIZE;
//    if (flameCount < FLAME_HISTORY_SIZE) {
//        flameCount++;
//    }
//
//	    // --- add to graph ---
//	    Flame_on.addDataPoint(flame_value);
//
//
//
//	updateInfoWidgetPosition();
//}

void Screen6View:: Flame_onClicked(AbstractDataGraph::GraphClickEvent value)
{
	if(value.clickEvent.getType() == ClickEvent::PRESSED)
	{
		lastIndex = value.index;
		updateInfoWidgetPosition();
	}
}

void Screen6View::Flame_onDragged(AbstractDataGraph::GraphDragEvent value)
{
	lastIndex = value.index;
	updateInfoWidgetPosition();
}


void Screen6View::updateInfoWidgetPosition()
{
//	info_select1.moveTo(
//					Flame_on.getX() + Flame_on.indexToScreenX(lastIndex) + Flame_on.getGraphAreaMarginLeft(),
//					Flame_on.getY() + Flame_on.indexToScreenY(lastIndex) + Flame_on.getGraphAreaMarginTop());
//
////	info_select1.updateString(Flame_on.indexToDataPointYAsInt(lastIndex));
//    if (lastIndex < flameCount)
//    {
//        int dataIndex = (flameWriteIndex - flameCount + lastIndex + FLAME_HISTORY_SIZE) % FLAME_HISTORY_SIZE;
//        info_select1.updateString(flameHistory[dataIndex]);
//    }

	if (flameCount == 0)
	        return;

	    int dataIndex;
	    if (showPresent)
	    {
	        // Present mode → index relative to newest data
	        if (lastIndex >= flameCount) lastIndex = flameCount - 1;
	        dataIndex = (flameWriteIndex - flameCount + lastIndex + FLAME_HISTORY_SIZE) % FLAME_HISTORY_SIZE;
	    }
	    else
	    {
	        // Past mode → index relative to oldest data
	        if (lastIndex >= flameCount) lastIndex = flameCount - 1;
	        dataIndex = (flameWriteIndex - flameCount + lastIndex + FLAME_HISTORY_SIZE) % FLAME_HISTORY_SIZE;
	    }

	    // Move info widget
	    info_select1.moveTo(
	        Flame_on.getX() + Flame_on.indexToScreenX(lastIndex) + Flame_on.getGraphAreaMarginLeft(),
	        Flame_on.getY() + Flame_on.indexToScreenY(lastIndex) + Flame_on.getGraphAreaMarginTop()
	    );

	    // Update string with selected value
	    info_select1.updateString(flameHistory[dataIndex]);
	    info_select1.invalidate();
}

//void Screen6View::past_clicked()
//{
//    showPresent = false;
//    lastIndex = 0; // start from oldest
//    updateInfoWidgetPosition();
//}
//void Screen6View::present_clicked()
//{
//    showPresent = true;
//    lastIndex = flameCount > 0 ? flameCount - 1 : 0; // latest point
//    updateInfoWidgetPosition();
//}

void Screen6View::addDataToGraphs(int flame_value)
{
    // Always update buffer
    flameHistory[flameWriteIndex] = flame_value;
    flameWriteIndex = (flameWriteIndex + 1) % FLAME_HISTORY_SIZE;
    if (flameCount < FLAME_HISTORY_SIZE) {
        flameCount++;
    }

    // Only update live graph in present mode
    if (showPresent)
    {
        Flame_on.addDataPoint(flame_value);
    }

    updateInfoWidgetPosition();
}

void Screen6View::past_clicked()
{
    showPresent = false;
    lastIndex = 0;

    Flame_on.clear();

    // Load full history once
    for (int i = 0; i < flameCount; i++)
    {
        int dataIndex = (flameWriteIndex - flameCount + i + FLAME_HISTORY_SIZE) % FLAME_HISTORY_SIZE;
        Flame_on.addDataPoint(flameHistory[dataIndex]);
    }

    // Enable scrolling interaction
    Flame_on.setTouchable(true);
    updateInfoWidgetPosition();
}


void Screen6View::present_clicked()
{
    showPresent = true;
    lastIndex = flameCount > 0 ? flameCount - 1 : 0; // latest point

    // Clear the graph
    Flame_on.clear();

    // Refill graph with current history
    for (int i = 0; i < flameCount; i++)
    {
        int dataIndex = (flameWriteIndex - flameCount + i + FLAME_HISTORY_SIZE) % FLAME_HISTORY_SIZE;
        Flame_on.addDataPoint(flameHistory[dataIndex]);
    }

    updateInfoWidgetPosition();
}

