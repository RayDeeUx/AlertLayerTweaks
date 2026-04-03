#include <Geode/modify/FLAlertLayer.hpp>
#include "Utils.hpp"

using namespace geode::prelude;

class $modify(MyFLAlertLayer, FLAlertLayer) {
	static void onModify(auto& self) {
		(void) self.setHookPriority("FLAlertLayer::show", -3999);
	}
	bool init(FLAlertLayerProtocol* delegate, char const* title, gd::string desc, char const* btn1, char const* btn2, float width, bool scroll, float height, float textScale) {
		bool isModsLayer = CCDirector::get()->getRunningScene()->getChildByID("ModsLayer");
		if (!Utils::modEnabled() || (!isModsLayer && Utils::getBool("modsLayer")) || !exact_cast<FLAlertLayer*>(this)) {
			return FLAlertLayer::init(delegate, title, desc, btn1, btn2, width, scroll, height, textScale);
		}
		std::string titleString = title;
		std::string descString = desc;
		bool desiredScroll = scroll;
		float desiredScale = textScale;
		float desiredWidth = width;
		float desiredHeight = height;
		if (Utils::getBool("logging")) {
			log::info("-- [BEFORE ALERTLAYERTWEAKS] --");
			log::info("title: {}", titleString);
			log::info("desc: {}", descString);
			if (btn1) log::info("btn1: {}", btn1);
			if (btn2) log::info("btn2: {}", btn2);
			log::info("width: {}", desiredWidth);
			log::info("scroll: {}", desiredScroll);
			log::info("height: {}", desiredHeight);
			log::info("textScale: {}", desiredScale);
			log::info("bouncing: {}", m_noElasticity);
			log::info("friendly reminder to check if \"Fast Menu\" is enabled inside your in-game settings too :)");
			log::info("also, there's a small chance text contents may have changed based on what mods you have installed. consult your mods list to confirm.");
		}
		if (Utils::getInt("textScroll") < 1) {
			if (!desiredScroll) {
				desiredScale = static_cast<float>(Utils::getDouble("textScale"));
				if (desiredScale > 1.0f) desiredScale = 1.0f;
			} else desiredHeight = 300.f;
			if (width <= 420.f) {
				desiredWidth = static_cast<float>(width * Utils::getDouble("flAlertWidthMultiplier"));
				if (desiredWidth >= 420.f) desiredWidth = 420.f;
			}
		} else {
			desiredWidth = 420.f;
			desiredHeight = 300.f;
			desiredScroll = (Utils::getInt("textScroll") != -1);
		}
		if (Utils::getInt("bouncingTransition") != 0) {
			m_noElasticity = (Utils::getInt("bouncingTransition") == -1);
		}
		if (Utils::getBool("logging")) {
			log::info("-- [AFTER ALERTLAYERTWEAKS] --");
			log::info("title: {}", titleString);
			log::info("desc: {}", descString);
			if (btn1) log::info("btn1: {}", btn1);
			if (btn2) log::info("btn2: {}", btn2);
			log::info("width: {}", desiredWidth);
			log::info("scroll: {}", desiredScroll);
			log::info("height: {}", desiredHeight);
			log::info("textScale: {}", desiredScale);
			log::info("bouncing: {}", m_noElasticity);
			log::info("friendly reminder to check if \"Fast Menu\" is enabled inside your in-game settings too :)");
			log::info("also, there's a small chance text contents may have changed based on what mods you have installed. consult your mods list to confirm.");
		}
		return FLAlertLayer::init(delegate, title, desc, btn1, btn2, desiredWidth, desiredScroll, desiredHeight, desiredScale);
	}
	void show() {
		FLAlertLayer::show();
		bool isModsLayer = CCDirector::get()->getRunningScene()->getChildByID("ModsLayer");
		if (!this->m_mainLayer || !Utils::modEnabled() || (!isModsLayer && Utils::getBool("modsLayer")) || !exact_cast<FLAlertLayer*>(this)) return;
		this->setColor(geode::Mod::get()->getSettingValue<cocos2d::ccColor3B>("backdropColor"));
		this->setOpacity(geode::Mod::get()->getSettingValue<int>("backdropOpacity"));
		bool timestep = false;
		for (CCNode* child : CCArrayExt<CCNode*>(this->m_mainLayer->getChildren())) {
			const std::string& nodeID = child->getID();
			if (geode::utils::string::startsWith(nodeID, "timestepyt") && !timestep) {
				timestep = true;
				continue; // dont touch deltarune textboxes stuff
			}
			if (geode::cocos::getObjectName(child) == "cocos2d::extension::CCScale9Sprite" || geode::cocos::getObjectName(child) == "cocos2d::CCSprite") {
				if (child->getID() == "background" && geode::cocos::getObjectName(child) == "cocos2d::extension::CCScale9Sprite") continue;
				child->setVisible(false);
			}
		}
		if (timestep || !this->m_mainLayer->getChildByID("background")) return; // dont add custom backgrounds if deltarune textboxes is around
		const std::filesystem::path& customBGFile = geode::Mod::get()->getSettingValue<std::filesystem::path>("customBackground");
		if (std::filesystem::exists(customBGFile)) {
			cocos2d::extension::CCScale9Sprite* bg = static_cast<cocos2d::extension::CCScale9Sprite*>(this->m_mainLayer->getChildByID("background"));
			CCNode* newBGToAdd = nullptr;
			if (geode::Mod::get()->getSettingValue<std::string>("customBackgroundAsNineSliceOrScale9") == "NineSlice" && customBGFile.extension().string() == ".png") {
				geode::NineSlice* newBackgroundSlice = geode::NineSlice::create(geode::utils::string::pathToString(customBGFile).c_str());
				newBackgroundSlice->setContentSize(bg->getContentSize());
				newBackgroundSlice->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customBackgroundOpacity"), 0, 255));
				newBGToAdd = newBackgroundSlice;
			} else if (geode::Mod::get()->getSettingValue<std::string>("customBackgroundAsNineSliceOrScale9") == "CCScale9Sprite" && customBGFile.extension().string() == ".png") {
				cocos2d::extension::CCScale9Sprite* newBackgroundScale9 = cocos2d::extension::CCScale9Sprite::create(geode::utils::string::pathToString(customBGFile).c_str());
				newBackgroundScale9->setContentSize(bg->getContentSize());
				newBackgroundScale9->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customBackgroundOpacity"), 0, 255));
				newBGToAdd = newBackgroundScale9;
			} else {
				CCSprite* newBackground = CCSprite::create(geode::utils::string::pathToString(customBGFile).c_str());
				const float bgW = bg->getContentWidth();
				const float bgH = bg->getContentHeight();
				const float nbW = newBackground->getContentWidth();
				const float nbH = newBackground->getContentHeight();
				newBackground->setScaleX((nbW > 0.0f) ? (bgW / nbW) : 1.0f);
				newBackground->setScaleY((nbH > 0.0f) ? (bgH / nbH) : 1.0f);
				newBackground->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customBackgroundOpacity"), 0, 255));
				newBGToAdd = newBackground;
			}
			newBGToAdd->setZOrder(bg->getZOrder());
			newBGToAdd->setPosition(bg->getPosition());
			newBGToAdd->ignoreAnchorPointForPosition(bg->isIgnoreAnchorPointForPosition());
			newBGToAdd->setID("custom-background"_spr);
			if (this->m_mainLayer) this->m_mainLayer->addChild(newBGToAdd);
		} else if (this->m_mainLayer->getChildByID("background")) {
			this->m_mainLayer->getChildByID("background")->setVisible(true);
		}
	}
};
