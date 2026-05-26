#ifndef SCREEN8VIEW_HPP
#define SCREEN8VIEW_HPP

#include <gui_generated/screen8_screen/Screen8ViewBase.hpp>
#include <gui/screen8_screen/Screen8Presenter.hpp>

class Screen8View : public Screen8ViewBase
{
public:
    Screen8View();
    virtual ~Screen8View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    virtual void addLpgDataToGraphs(float lpg_value);

    virtual void addCoDataToGraphs(float co_value);

    virtual void addSmokeDataToGraphs(float smoke_value);

    virtual void Click_graph(AbstractDataGraph::GraphClickEvent value);

    virtual void drag_graph(AbstractDataGraph::GraphDragEvent value);

protected:

    void updateInfoWidgetPosition();

    int currentLpg;

    int currentCo;

    int currentSmoke;

    int lastIndex;
};

#endif // SCREEN8VIEW_HPP
