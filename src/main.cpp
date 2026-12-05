#include <Geode/Geode.hpp>
#include <Geode/modify/CCDrawNode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;

class $modify(EclipseSolidWaveStreak, HardStreak) {
    void updateStroke(float dt) {
        HardStreak::updateStroke(dt);
        this->setBlendFunc({ GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
    }
};

class $modify(EclipseSolidWaveDraw, CCDrawNode) {
    bool drawPolygon(CCPoint* verts, unsigned int count, const ccColor4F& fillColor, float borderWidth, const ccColor4F& borderColor) {
        if (typeinfo_cast<HardStreak*>(this)) {
            this->setBlendFunc({ GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
        }
        return CCDrawNode::drawPolygon(verts, count, fillColor, borderWidth, borderColor);
    }
};
