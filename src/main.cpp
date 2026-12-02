#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;

class $modify(MySolidWaveTrail, HardStreak) {
    void updateStroke(float dt) {
        HardStreak::updateStroke(dt);

        if (Mod::get()->getSettingValue<bool>("solid-trail")) {
            this->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
            this->setOpacity(255);
        }

        if (Mod::get()->getSettingValue<bool>("custom-color")) {
            auto color = Mod::get()->getSettingValue<ccColor3B>("trail-color");
            this->setColor(color);
        }
    }
};
