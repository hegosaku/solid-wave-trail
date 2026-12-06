#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;

class $modify(ClassicHardStreak, HardStreak) {
    static void onModify(auto& self) {
        // В Geode v5 Priority::VeryLate гарантирует выполнение ПОСЛЕ QOLMod
        if (auto hook = self.getHook("HardStreak::updateStroke")) {
            hook.unwrap()->setPriority(Priority::VeryLate);
        }
    }

    void updateStroke(float dt) {
        // 1. Оригинал и QOLMod обновляют точки, цвет, прозрачность, размер и m_isSolid
        HardStreak::updateStroke(dt);

        if (!m_pointArray || m_pointArray->count() < 2) return;

        // 2. Очищаем полигональный меш 2.2, сохраняя BlendFunc от QOLMod
        this->clear();

        ccColor4F color = ccc4FFromccc3B(this->getColor());
        color.a = this->getOpacity() / 255.0f;

        // Если в QOLMod включён Solid Wave Trail
        if (m_isSolid) {
            color.a = 1.0f;
        }

        float halfWidth = (m_pulseSize * m_waveSize) * 2.5f;
        unsigned int count = m_pointArray->count();

        for (unsigned int i = 0; i < count - 1; ++i) {
            auto p1 = static_cast<CCPointObject*>(m_pointArray->objectAtIndex(i))->getPoint();
            auto p2 = static_cast<CCPointObject*>(m_pointArray->objectAtIndex(i + 1))->getPoint();

            if (p1.getDistanceSq(p2) < 0.0001f) continue;

            // Отдельные сегменты с выступающими концами создают ромбы на сгибах
            this->drawSegment(p1, p2, halfWidth, color);
        }
    }
};
