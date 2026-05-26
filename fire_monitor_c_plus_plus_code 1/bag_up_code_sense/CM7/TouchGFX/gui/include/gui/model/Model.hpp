#ifndef MODEL_HPP
#define MODEL_HPP
#include "main.h"
class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    //virtual void set_adc(int adc_value) {};


protected:
    ModelListener* modelListener;


};

#endif // MODEL_HPP
