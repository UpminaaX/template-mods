#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/UILayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <random>
#include <vector>
#include <string>

using namespace geode::prelude;

CCDrawNode* g_fakeTapNode = nullptr;

const std::vector<std::string> PUSH_SOUNDS = {
    "push1.ogg"
};

const std::vector<std::string> RELEASE_SOUNDS = {
    "release1.ogg"
};

std::string getRandomSound(const std::vector<std::string>& list) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, list.size() - 1);
    return list[dist(gen)];
}

float getRandomPitch() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.96f, 1.04f);
    return dist(gen);
}

class $modify(FakeTapUILayer, UILayer) {
    bool init(GJBaseGameLayer* layer) {
        if (!UILayer::init(layer)) return false;

        g_fakeTapNode = CCDrawNode::create();
        g_fakeTapNode->drawDot(CCPointZero, 18.0f, ccc4f(1.0f, 1.0f, 1.0f, 0.45f));
        g_fakeTapNode->setVisible(false);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        g_fakeTapNode->setPosition({ winSize.width - 90.0f, 70.0f });

        this->addChild(g_fakeTapNode, 999);
        return true;
    }
};

class $modify(CleanupPlayLayer, PlayLayer) {
    void onQuit() {
        g_fakeTapNode = nullptr;
        PlayLayer::onQuit();
    }
};

class $modify(CustomClickLayer, GJBaseGameLayer) {
    void pushButton(int state, bool player1) {
        GJBaseGameLayer::pushButton(state, player1);

        if (g_fakeTapNode) {
            static std::random_device rd;
            static std::mt19937 gen(rd());
            std::uniform_real_distribution<float> jitter(-4.0f, 4.0f);

            auto winSize = CCDirector::sharedDirector()->getWinSize();
            g_fakeTapNode->setPosition({
                (winSize.width - 90.0f) + jitter(gen),
                70.0f + jitter(gen)
            });
            g_fakeTapNode->setVisible(true);
        }

        if (!PUSH_SOUNDS.empty()) {
            std::string file = (Mod::get()->getResourcesDir() / getRandomSound(PUSH_SOUNDS)).string();
            FMODAudioEngine::sharedEngine()->playEffect(
                file, 1.0f, 0.0f, 1.0f, getRandomPitch()
            );
        }
    }

    void releaseButton(int state, bool player1) {
        GJBaseGameLayer::releaseButton(state, player1);

        if (g_fakeTapNode) {
            g_fakeTapNode->setVisible(false);
        }

        if (!RELEASE_SOUNDS.empty()) {
            std::string file = (Mod::get()->getResourcesDir() / getRandomSound(RELEASE_SOUNDS)).string();
            FMODAudioEngine::sharedEngine()->playEffect(
                file, 1.0f, 0.0f, 0.85f, getRandomPitch()
            );
        }
    }
};
