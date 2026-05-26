#include <gui/containers/info_select_smoke.hpp>

info_select_smoke::info_select_smoke()
{

}

void info_select_smoke::initialize()
{
    info_select_smokeBase::initialize();
}

void info_select_smoke::updateStringSmoke(float lpg, float co, float smoke)
{
	Unicode::snprintf(texTArea1Buffer, TEXTAREA1_SIZE,"LPG:%.2f CO:%.2f Smoke:%.2f",lpg, co, smoke);
	texTArea1.invalidate();
}
