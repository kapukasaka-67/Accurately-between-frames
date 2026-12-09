#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(BufferLayer, GJBaseGameLayer) {
    struct Fields {
        float pending[2] = {0.f, 0.f};     // seconds left on a buffered click
        bool held[2] = {false, false};     // is the button physically down
        bool releaseNext[2] = {false, false};
        bool firing = false;               // bypass our own hook
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        auto f = m_fields.self();
        if (f->firing || button != 1) {
            GJBaseGameLayer::handleButton(down, button, isPlayer1);
            return;
        }
        int i = isPlayer1 ? 0 : 1;
        f->held[i] = down;
        if (down) {
            auto player = isPlayer1 ? m_player1 : m_player2;
            // only buffer clicks made while airborne
            if (player && !player->m_isOnGround) {
                f->pending[i] = static_cast<float>(
                    Mod::get()->getSettingValue<double>("window") / 1000.0
                );
            }
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
        auto f = m_fields.self();
        for (int i = 0; i < 2; i++) {
            bool p1 = (i == 0);
            auto player = p1 ? m_player1 : m_player2;
            if (!player) continue;

            if (f->releaseNext[i]) {
                f->releaseNext[i] = false;
                f->firing = true;
                GJBaseGameLayer::handleButton(false, 1, p1);
                f->firing = false;
            }
            if (f->pending[i] > 0.f) {
                f->pending[i] -= dt;
                if (player->m_isOnGround) {
                    f->pending[i] = 0.f;
                    f->firing = true;
                    GJBaseGameLayer::handleButton(true, 1, p1);
                    f->firing = false;
                    // click was already released in the air: release next step
                    if (!f->held[i]) f->releaseNext[i] = true;
                }
            }
        }
    }
};
