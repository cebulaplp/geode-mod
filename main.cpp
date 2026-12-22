#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AutoPlayLayer, PlayLayer) {
    struct Fields {
        bool m_botActive = false;
        float m_timer = 0.f;
        bool m_holding = false;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        m_fields->m_botActive = Mod::get()->getSettingValue<bool>("enabled");
        m_fields->m_timer = 0.f;
        m_fields->m_holding = false;

        if (m_fields->m_botActive) {
            log::info("[AutoBot] włączony");
        }

        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->m_timer = 0.f;
        m_fields->m_holding = false;

        if (Mod::get()->getSettingValue<bool>("enabled")) {
            m_fields->m_botActive = true;
        }
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        bool enabled = Mod::get()->getSettingValue<bool>("enabled");

        if (!enabled) {
            m_fields->m_botActive = false;
            if (m_fields->m_holding) {
                this->handleButton(false, 1, true);
                m_fields->m_holding = false;
            }
            return;
        }

        if (Mod::get()->getSettingValue<bool>("only-normal") && m_isPracticeMode) {
            return;
        }

        m_fields->m_botActive = true;
        m_fields->m_timer += dt;

        float delay = Mod::get()->getSettingValue<float>("delay");
        if (m_fields->m_timer < delay) return;

        // trzyma jump non-stop – widzisz jak leci
        if (m_player1 && !m_player1->m_isDead) {
            if (!m_fields->m_holding) {
                this->handleButton(true, 1, true);
                m_fields->m_holding = true;
            }
        } else {
            m_fields->m_holding = false;
        }
    }
};
