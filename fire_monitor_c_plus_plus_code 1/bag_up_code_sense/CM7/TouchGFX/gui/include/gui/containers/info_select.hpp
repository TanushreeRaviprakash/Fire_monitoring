#ifndef INFO_SELECT_HPP
#define INFO_SELECT_HPP

#include <gui_generated/containers/info_selectBase.hpp>

class info_select : public info_selectBase
{
public:
    info_select();
    virtual ~info_select() {}

    virtual void initialize();

    void updateString(int value);
protected:
};

#endif // INFO_SELECT_HPP
