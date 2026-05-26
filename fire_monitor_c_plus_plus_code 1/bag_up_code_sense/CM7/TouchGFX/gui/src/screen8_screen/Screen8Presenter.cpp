#include <gui/screen8_screen/Screen8View.hpp>
#include <gui/screen8_screen/Screen8Presenter.hpp>

Screen8Presenter::Screen8Presenter(Screen8View& v)
    : view(v)
{

}

void Screen8Presenter::activate()
{

}

void Screen8Presenter::deactivate()
{

}

void Screen8Presenter::set_lpg(float lpg_value)
{
    view.addLpgDataToGraphs(lpg_value);
}

void Screen8Presenter::set_co(float co_value)
{
    view.addCoDataToGraphs(co_value);
}

void Screen8Presenter::set_smoke(float smoke_value)
{
    view.addSmokeDataToGraphs(smoke_value);
}
