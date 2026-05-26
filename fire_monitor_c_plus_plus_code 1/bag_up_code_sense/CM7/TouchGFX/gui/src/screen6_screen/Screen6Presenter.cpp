#include <gui/screen6_screen/Screen6View.hpp>
#include <gui/screen6_screen/Screen6Presenter.hpp>

Screen6Presenter::Screen6Presenter(Screen6View& v)
    : view(v)
{

}

void Screen6Presenter::activate()
{

}

void Screen6Presenter::deactivate()
{

}

void Screen6Presenter::set_flame(int flame_value)
{
	view.addDataToGraphs(flame_value);
}
