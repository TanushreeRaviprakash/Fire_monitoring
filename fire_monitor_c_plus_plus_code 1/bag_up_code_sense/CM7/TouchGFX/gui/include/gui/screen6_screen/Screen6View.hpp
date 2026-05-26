#ifndef SCREEN6VIEW_HPP
#define SCREEN6VIEW_HPP

#include <gui_generated/screen6_screen/Screen6ViewBase.hpp>
#include <gui/screen6_screen/Screen6Presenter.hpp>

class Screen6View : public Screen6ViewBase
{
public:
    Screen6View();
    virtual ~Screen6View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void addDataToGraphs(int flame_value);

    virtual void Flame_onClicked(AbstractDataGraph::GraphClickEvent value);

    virtual void Flame_onDragged(AbstractDataGraph::GraphDragEvent value);

    virtual void past_clicked();

    virtual void present_clicked();



protected:

    void updateInfoWidgetPosition();


    int lastIndex;
};

#endif // SCREEN6VIEW_HPP
