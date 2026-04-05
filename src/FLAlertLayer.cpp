#include <Geode/modify/FLAlertLayer.hpp>

using namespace geode::prelude;

class QuickPopup final : public FLAlertLayer {};

class $modify(MyFLAlertLayer, FLAlertLayer) {
	static void onModify(auto& self) {
		(void) self.setHookPriority("FLAlertLayer::show", -3999);
	}
	bool init(FLAlertLayerProtocol* delegate, char const* title, gd::string desc, char const* btn1, char const* btn2, float width, bool scroll, float height, float textScale) {
		bool isModsLayer = CCScene::get()->getChildByID("ModsLayer");
		if (!geode::Mod::get()->getSettingValue<bool>("enabled") || (!isModsLayer && geode::Mod::get()->getSettingValue<bool>("modsLayer")) || (!geode::Mod::get()->getSettingValue<bool>("mildlyMoreAggressiveMatching") && !exact_cast<FLAlertLayer*>(this)) || (geode::Mod::get()->getSettingValue<bool>("mildlyMoreAggressiveMatching") && !typeinfo_cast<FLAlertLayer*>(this))) {
			return FLAlertLayer::init(delegate, title, desc, btn1, btn2, width, scroll, height, textScale);
		}
		std::string titleString = title;
		std::string descString = desc;
		bool desiredScroll = scroll;
		float desiredScale = textScale;
		float desiredWidth = width;
		float desiredHeight = height;
		if (geode::Mod::get()->getSettingValue<bool>("logging")) {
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
		if (geode::Mod::get()->getSettingValue<int64_t>("textScroll") < 1) {
			if (!desiredScroll) {
				desiredScale = static_cast<float>(geode::Mod::get()->getSettingValue<double>("textScale"));
				if (desiredScale > 1.0f) desiredScale = 1.0f;
			} else desiredHeight = 300.f;
			if (width <= 420.f) {
				desiredWidth = static_cast<float>(width * geode::Mod::get()->getSettingValue<double>("flAlertWidthMultiplier"));
				if (desiredWidth >= 420.f) desiredWidth = 420.f;
			}
		} else {
			desiredWidth = 420.f;
			desiredHeight = 300.f;
			desiredScroll = (geode::Mod::get()->getSettingValue<int64_t>("textScroll") != -1);
		}
		if (geode::Mod::get()->getSettingValue<int64_t>("bouncingTransition") != 0) {
			m_noElasticity = (geode::Mod::get()->getSettingValue<int64_t>("bouncingTransition") == -1);
		}
		if (geode::Mod::get()->getSettingValue<bool>("logging")) {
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
		this->setUserFlag("can_add_background"_spr);
		return FLAlertLayer::init(delegate, title, desc, btn1, btn2, desiredWidth, desiredScroll, desiredHeight, desiredScale);
	}
	void show() {
		FLAlertLayer::show();
		bool isModsLayer = CCScene::get()->getChildByID("ModsLayer");
		if (!this->getUserFlag("can_add_background"_spr) || !this->getChildByID("main-layer") || !geode::Mod::get()->getSettingValue<bool>("enabled") || (!isModsLayer && geode::Mod::get()->getSettingValue<bool>("modsLayer")) || (!geode::Mod::get()->getSettingValue<bool>("mildlyMoreAggressiveMatching") && !exact_cast<FLAlertLayer*>(this)) || (geode::Mod::get()->getSettingValue<bool>("mildlyMoreAggressiveMatching") && !typeinfo_cast<FLAlertLayer*>(this))) return;
		this->setColor(geode::Mod::get()->getSettingValue<cocos2d::ccColor3B>("backdropColor"));
		this->setOpacity(geode::Mod::get()->getSettingValue<int>("backdropOpacity"));
		bool timestep = false;
		for (CCNode* child : CCArrayExt<CCNode*>(this->getChildByID("main-layer")->getChildren())) {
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
		if (timestep || !this->querySelector("main-layer > background")) return; // dont add custom backgrounds if deltarune textboxes is around
		const std::filesystem::path& customBGFile = geode::Mod::get()->getSettingValue<std::filesystem::path>("customBackground");
		const std::filesystem::path& customCornerTopLeftFile = geode::Mod::get()->getSettingValue<std::filesystem::path>("customCornerTopLeft");
		const std::filesystem::path& customCornerTopRightFile = geode::Mod::get()->getSettingValue<std::filesystem::path>("customCornerTopRight");
		const std::filesystem::path& customCornerBottomLeftFile = geode::Mod::get()->getSettingValue<std::filesystem::path>("customCornerBottomLeft");
		const std::filesystem::path& customCornerBottomRightFile = geode::Mod::get()->getSettingValue<std::filesystem::path>("customCornerBottomRight");
		std::error_code ea, eb, ec, ed, ee;
		auto bgExists = std::filesystem::exists(customBGFile, ea);
		auto tlExists = std::filesystem::exists(customCornerTopLeftFile, eb);
		auto trExists = std::filesystem::exists(customCornerTopRightFile, ec);
		auto blExists = std::filesystem::exists(customCornerBottomLeftFile, ed);
		auto brExists = std::filesystem::exists(customCornerBottomRightFile, ee);
		auto canAddBG = !ea && bgExists;
		if (canAddBG) {
			cocos2d::extension::CCScale9Sprite* bg = static_cast<cocos2d::extension::CCScale9Sprite*>(this->querySelector("main-layer > background"));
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
			if (this->getChildByID("main-layer")) this->getChildByID("main-layer")->addChild(newBGToAdd);
		} else if (this->querySelector("main-layer > background")) {
			this->querySelector("main-layer > background")->setVisible(true);
		}
		CCNode* sillyContainer = nullptr;
		if (this->querySelector("main-layer > background") && (tlExists || trExists || blExists || brExists)) {
			sillyContainer = CCNode::create();
			sillyContainer->setContentSize(this->querySelector("main-layer > background")->getContentSize());
			sillyContainer->setAnchorPoint(this->querySelector("main-layer > background")->getAnchorPoint());
			sillyContainer->setPosition(this->querySelector("main-layer > background")->getPosition());
			sillyContainer->setZOrder(this->querySelector("main-layer > background")->getZOrder());
			sillyContainer->setID("custom-corner-sprites-containers"_spr);
			this->getChildByID("main-layer")->addChild(sillyContainer);
			this->querySelector("main-layer > background")->setZOrder(this->querySelector("main-layer > background")->getZOrder() - 1);
		}
		const float customCornerSpriteWidthOrHeight = std::clamp<float>(geode::Mod::get()->getSettingValue<float>("customCornerSpriteWidthOrHeight"), 0.f, 50.f);
		if (!eb && tlExists) {
			CCSprite* tlSprite = CCSprite::create(geode::utils::string::pathToString(customCornerTopLeftFile).c_str());
			tlSprite->setScaleX((tlSprite->getContentWidth() > 0.0f) ? (customCornerSpriteWidthOrHeight / tlSprite->getContentWidth()) : 1.0f);
			tlSprite->setScaleY((tlSprite->getContentHeight() > 0.0f) ? (customCornerSpriteWidthOrHeight / tlSprite->getContentHeight()) : 1.0f);
			tlSprite->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customCornerTopLeftOpacity"), 0, 255));
			tlSprite->setAnchorPoint({0.f, 1.f});
			tlSprite->setID("custom-top-left-corner-sprite"_spr);
			if (sillyContainer) sillyContainer->addChildAtPosition(tlSprite, geode::Anchor::TopLeft);
		}
		if (!ec && trExists) {
			CCSprite* trSprite = CCSprite::create(geode::utils::string::pathToString(customCornerTopRightFile).c_str());
			trSprite->setScaleX((trSprite->getContentWidth() > 0.0f) ? (customCornerSpriteWidthOrHeight / trSprite->getContentWidth()) : 1.0f);
			trSprite->setScaleY((trSprite->getContentHeight() > 0.0f) ? (customCornerSpriteWidthOrHeight / trSprite->getContentHeight()) : 1.0f);
			trSprite->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customCornerTopRightOpacity"), 0, 255));
			trSprite->setAnchorPoint({1.f, 1.f});
			trSprite->setID("custom-top-right-corner-sprite"_spr);
			if (sillyContainer) sillyContainer->addChildAtPosition(trSprite, geode::Anchor::TopRight);
		}
		if (!ed && blExists) {
			CCSprite* blSprite = CCSprite::create(geode::utils::string::pathToString(customCornerBottomLeftFile).c_str());
			blSprite->setScaleX((blSprite->getContentWidth() > 0.0f) ? (customCornerSpriteWidthOrHeight / blSprite->getContentWidth()) : 1.0f);
			blSprite->setScaleY((blSprite->getContentHeight() > 0.0f) ? (customCornerSpriteWidthOrHeight / blSprite->getContentHeight()) : 1.0f);
			blSprite->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customCornerBottomLeftOpacity"), 0, 255));
			blSprite->setAnchorPoint({0.f, 0.f});
			blSprite->setID("custom-bottom-left-corner-sprite"_spr);
			if (sillyContainer) sillyContainer->addChildAtPosition(blSprite, geode::Anchor::BottomLeft);
		}
		if (!ee && brExists) {
			CCSprite* brSprite = CCSprite::create(geode::utils::string::pathToString(customCornerBottomRightFile).c_str());
			brSprite->setScaleX((brSprite->getContentWidth() > 0.0f) ? (customCornerSpriteWidthOrHeight / brSprite->getContentWidth()) : 1.0f);
			brSprite->setScaleY((brSprite->getContentHeight() > 0.0f) ? (customCornerSpriteWidthOrHeight / brSprite->getContentHeight()) : 1.0f);
			brSprite->setOpacity(std::clamp<int>(geode::Mod::get()->getSettingValue<int>("customCornerBottomRightOpacity"), 0, 255));
			brSprite->setAnchorPoint({1.f, 0.f});
			brSprite->setID("custom-bottom-right-corner-sprite"_spr);
			if (sillyContainer) sillyContainer->addChildAtPosition(brSprite, geode::Anchor::BottomRight);
		}
		if (!ea && bgExists) {
			geode::Loader::get()->queueInMainThread([fooBar = geode::Ref(this)]() {
				if (typeinfo_cast<cocos2d::extension::CCScale9Sprite*>(fooBar->getChildByIDRecursive("background"))) fooBar->getChildByIDRecursive("background")->setVisible(false);
			});
		}
	}
};