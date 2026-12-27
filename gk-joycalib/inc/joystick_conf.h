#ifndef JOYSTICK_CONF_H
#define JOYSTICK_CONF_H

#include "json.hpp"
#include <string>

using json = nlohmann::json;

struct joystick_calib
{
    int left, right, top, bottom, centre_x, centre_y;
};

struct joystick_axis_pair_definition
{
    std::string name;
    int naxes;
};

json joystick_conf_read();
int joystick_conf_write(const json &j);
int joystick_conf_add_calib(json &j, unsigned int axis_pair, const joystick_calib &calib);
int joystick_conf_set_deadzones(json &j, unsigned int digital_deadzone, unsigned int analog_deadzone);
int joystick_conf_apply_calib(const json &j);
joystick_axis_pair_definition joystick_get_axis_pair(unsigned int axis_pair);
unsigned int joystick_naxes();

#endif