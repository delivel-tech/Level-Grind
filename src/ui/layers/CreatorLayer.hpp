#include <Geode/Geode.hpp>
#include <chrono>
#include "../BaseLayer.hpp"
#include "Geode/utils/async.hpp"
#include "Geode/utils/web.hpp"

using namespace geode::prelude;

namespace levelgrind {

class CreatorLayer : public BaseLayer {
public:
    static CreatorLayer* create();

private:
    bool init() override;
    bool initFarMenus();
    bool initMd();

    bool initCategoryScroll(std::initializer_list<CCMenuItemSpriteExtra*> topRow,
        std::initializer_list<CCMenuItemSpriteExtra*> bottomRow);

    Ref<CCGLProgram> m_categoryFade;
    CCMenu* m_catMenu = nullptr;
    std::vector<Ref<CCMenuItemSpriteExtra>> m_cats;

#ifdef GEODE_IS_DESKTOP
    void tickIdleScroll(float dt);
    void resetIdleScroll();
    void onExit() override;
    std::vector<float> m_categoryHomeX;
    CCNode* m_categoryBar = nullptr;
    CCPoint m_lastMouse;
    float m_lastContentX = 0.f;
    float m_idleSeconds = 0.f;
    float m_idleOffset = 0.f;
    float m_cycleWidth = 0.f;
    float m_viewportLeft = 0.f;
    bool m_idleScrolling = false;
#endif

    TaskHolder<web::WebResponse> m_listener;

    void updateBadges();
    void applyConsent();
    void refreshRank();
    bool rankedFeatureAllowed();
    enum class RankState { Unknown, Checking, Ranked, Unranked, Unavailable };
    RankState m_rank = RankState::Unknown;
    TaskHolder<web::WebResponse> m_selfBanTask;
    bool m_rankBanSent = false;
    bool m_rankPending = false;
    int m_rankResponseCode = 0;
    int m_rankAccount = -1;
    std::chrono::steady_clock::time_point m_rankRetry{};
    TaskHolder<web::WebResponse> m_rankTask;
    void onEnterTransitionDidFinish() override;
    bool m_consentAsked = false;
    void tickBadges(float);
    void onEnter() override;
    bool m_badgesAsked = false;

    ~CreatorLayer() {
        m_listener.cancel();
    }
};

}
