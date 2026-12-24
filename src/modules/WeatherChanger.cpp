#include "WeatherChanger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

WeatherChanger::WeatherChanger() : Module(0, Category::Category3, XS("Changes the weather")) {
    weather.add(XS("Clear"), 0).add(XS("Rain"), 1).add(XS("Snow"), 2);
    addEnum(XS("Weather"), XS(""), &weather, 1);
    addFloat(XS("Intensity"), XS("Intensity of the chosen weather"), &intensity, 13.5f, 1.0f, 30.0f, [this] { return weather.selected != 0; });
}

// 0x1894d0
std::string WeatherChanger::getName() {
    return XS("WeatherChanger");
}

// 0x189640
std::string WeatherChanger::getTranslationKey() {
    return XS("mod.weather_changer.name");
}
