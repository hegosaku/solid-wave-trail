#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>
#include <vector>

using namespace geode::prelude;

class $modify(ClassicHardStreak, HardStreak) {
    static void onModify(auto& self) {
        if (auto hook = self.getHook("HardStreak::updateStroke")) {
            hook.unwrap()->setPriority(Priority::Last);
        }
    }

    void updateStroke(float dt) {
        HardStreak::updateStroke(dt);

        if (!m_pointArray || m_pointArray->count() == 0) return;

        this->clear();

        CCPoint offset = this->getPosition();

        // Собираем все точки следа + текущую позицию самой волны (m_currentPoint)
        std::vector<CCPoint> points;
        unsigned int count = m_pointArray->count();
        points.reserve(count + 1);

        for (unsigned int i = 0; i < count; ++i) {
            if (auto node = static_cast<PointNode*>(m_pointArray->objectAtIndex(i))) {
                points.push_back(node->m_point - offset);
            }
        }
        // Добавляем текущую позицию головы волны, чтобы длинные отрезки не пропадали
        points.push_back(m_currentPoint - offset);

        if (points.size() < 2) return;

        ccColor3B col3 = this->getColor();
        float alpha = m_isSolid ? 1.0f : 0.55f;

        ccColor4F outerColor = {
            col3.r / 255.0f,
            col3.g / 255.0f,
            col3.b / 255.0f,
            alpha
        };

        ccColor4F innerColor = {1.0f, 1.0f, 1.0f, m_isSolid ? 1.0f : 0.7f};

        if (m_isSolid) {
            this->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
        } else {
            this->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
        }

        float halfWidth = (m_pulseSize * m_waveSize) * 3.0f;
        float innerHalf = halfWidth * 0.45f;

        for (size_t i = 0; i < points.size() - 1; ++i) {
            CCPoint p1 = points[i];
            CCPoint p2 = points[i + 1];

            CCPoint diff = p2 - p1;
            float len = diff.getLength();
            if (len < 0.0001f) continue;

            CCPoint dir = diff / len;
            CCPoint perp = CCPoint(-dir.y, dir.x) * halfWidth;
            CCPoint ext = dir * halfWidth;

            // Внешний цветной сегмент (против часовой стрелки, чтобы не отсекался)
            CCPoint outerQuad[4] = {
                p1 - ext - perp,
                p2 + ext - perp,
                p2 + ext + perp,
                p1 - ext + perp
            };
            this->drawPolygon(outerQuad, 4, outerColor, 0.0f, {0, 0, 0, 0});

            // Внутренний белый сегмент (даёт яркий белый ромб на каждом изломе)
            if (!m_isSolid) {
                CCPoint iPerp = CCPoint(-dir.y, dir.x) * innerHalf;
                CCPoint iExt = dir * innerHalf;
                CCPoint innerQuad[4] = {
                    p1 - iExt - iPerp,
                    p2 + iExt - iPerp,
                    p2 + iExt + iPerp,
                    p1 - iExt + iPerp
                };
                this->drawPolygon(innerQuad, 4, innerColor, 0.0f, {0, 0, 0, 0});
            }
        }
    }
};
