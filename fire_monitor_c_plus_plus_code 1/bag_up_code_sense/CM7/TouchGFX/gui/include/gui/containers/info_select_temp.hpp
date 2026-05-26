#ifndef INFO_SELECT_TEMP_HPP
#define INFO_SELECT_TEMP_HPP

#include <gui_generated/containers/info_select_tempBase.hpp>

class info_select_temp : public info_select_tempBase
{
public:
    info_select_temp();
    virtual ~info_select_temp() {}

    virtual void initialize();

    void updateStringTemp(int temperature, int humidity);
protected:
};

#endif // INFO_SELECT_TEMP_HPP
