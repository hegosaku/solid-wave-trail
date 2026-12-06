#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;

class $modify(ClassicHardStreak, HardStreak) {
    static void onModify(auto& self) {
        if (auto hook = self.getHook("HardStreak::updateStroke")) {
            hook.unwrap()->setPriority(Priority::Last);
        }
    }

    void updateStroke(float dt) {
        HardStreak::updateStroke(dt);

        if (!m_pointArray || m_pointArray->count() < 2) return;

        this->clear();

        ccColor4F color = ccc4FFromccc3B(this->getColor());
        color.a = this->getOpacity() / 255.0f;

        if (m_isSolid) {
            color.a = 1.0f;
        }

        float halfWidth = (m_pulseSize * m_waveSize) * 2.5f;
        unsigned int count = m_pointArray->count();

        for (unsigned int i = 0; i < count - 1; ++i) {
            auto node1 = static_cast<PointNode*>(m_pointArray->objectAtIndex(i));
            auto node2 = static_cast<PointNode*>(m_pointArray->objectAtIndex(i + 1));
            if (!node1 || !node2) continue;

            CCPoint p1 = node1->m_point;
            CCPoint p2 = node2->m_point;

            if (p1.getDistanceSq(p2) < 0.0001f) continue;

            this->drawSegment(p1, p2, halfWidth, color);
        }
    }
};
