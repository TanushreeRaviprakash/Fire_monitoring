#ifndef INFO_SELECT_SMOKE_HPP
#define INFO_SELECT_SMOKE_HPP

#include <gui_generated/containers/info_select_smokeBase.hpp>

class info_select_smoke : public info_select_smokeBase
{
public:
    info_select_smoke();
    virtual ~info_select_smoke() {}

    virtual void initialize();

    void updateStringSmoke(float lpg, float co, float smoke);
protected:
};

#endif // INFO_SELECT_SMOKE_HPP
