#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/LevelBrowserLayer.hpp>

namespace levelgrind {

inline cocos2d::CCScene* packBrowserScene(std::string const& name, GJSearchObject* search) {
    auto scene = LevelBrowserLayer::scene(search);
    if (!scene) return nullptr;
    if (auto title = geode::cast::typeinfo_cast<cocos2d::CCLabelProtocol*>(scene->getChildByIDRecursive("title"))) {
        title->setString(name.c_str());
    }
    for (auto id : {"refresh-menu", "next-page-menu", "page-menu"}) {
        if (auto node = scene->getChildByIDRecursive(id)) node->setVisible(false);
    }
    return scene;
}

}
