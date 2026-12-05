#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;

class $modify(MySolidWaveTrail, HardStreak) {
    void updateStroke(float dt) {
        HardStreak::updateStroke(dt);

        // Если переключатель включён — делаем след сплошным
        if (Mod::get()->getSettingValue<bool>("solid-trail")) {
            // Убираем прозрачность (делаем сегменты полностью непрозрачными)
            this->setOpacity(255);
            // Устанавливаем режим смешивания, который убирает "швы" и полупрозрачность
            this->setBlendFunc({ GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
        }
    }
};
