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

        // Убираем смещение, из-за которого след улетал вправо-вверх от волны
        CCPoint offset = this->getPosition();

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
        unsigned int count = m_pointArray->count();

        for (unsigned int i = 0; i < count - 1; ++i) {
            auto node1 = static_cast<PointNode*>(m_pointArray->objectAtIndex(i));
            auto node2 = static_cast<PointNode*>(m_pointArray->objectAtIndex(i + 1));
            if (!node1 || !node2) continue;

            // Переводим из мировых координат в локальные координаты следа
            CCPoint p1 = node1->m_point - offset;
            CCPoint p2 = node2->m_point - offset;

            CCPoint diff = p2 - p1;
            float len = diff.getLength();
            if (len < 0.0001f) continue;

            CCPoint dir = diff / len;
            CCPoint perp = CCPoint(-dir.y, dir.x) * halfWidth;
            CCPoint ext = dir * halfWidth;

            // 1. Внешний цветной сегмент
            CCPoint outerQuad[4] = {
                p1 - ext + perp,
                p2 + ext + perp,
                p2 + ext - perp,
                p1 - ext - perp
            };
            this->drawPolygon(outerQuad, 4, outerColor, 0.0f, {0, 0, 0, 0});

            // 2. Внутренний белый сегмент (если не Solid-режим QOLMod)
            if (!m_isSolid) {
                CCPoint iPerp = CCPoint(-dir.y, dir.x) * innerHalf;
                CCPoint iExt = dir * innerHalf;
                CCPoint innerQuad[4] = {
                    p1 - iExt + iPerp,
                    p2 + iExt + iPerp,
                    p2 + iExt - iPerp,
                    p1 - iExt - iPerp
                };
                this->drawPolygon(innerQuad, 4, innerColor, 0.0f, {0, 0, 0, 0});
            }
        }
    }
};
