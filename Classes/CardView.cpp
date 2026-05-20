#include "CardView.h"

USING_NS_CC;

const float CardView::CARD_WIDTH = 182;
const float CardView::CARD_HEIGHT = 282;

CardView* CardView::create(const Card& card) {
    auto p = new CardView();
    if (p && p->init(card)) {
        p->autorelease();
        return p;
    }
    CC_SAFE_DELETE(p);
    return nullptr;
}

bool CardView::init(const Card& card) {
    if (!Node::init()) return false;

    _card = card;
    setContentSize(Size(CARD_WIDTH, CARD_HEIGHT));
    setAnchorPoint(Vec2(0.5f, 0.5f));

    loadImages();
    refreshDisplay();

    return true;
}

// 正面 = 背景 + 大数字 + 小数字 + 花色；背面 = 背景 + 半透明遮罩
void CardView::loadImages() {
    _bgSprite = Sprite::create("res/card_general.png");
    if (_bgSprite) {
        _bgSprite->setPosition(Vec2(CARD_WIDTH / 2, CARD_HEIGHT / 2));
        addChild(_bgSprite);
    }

    _backOverlay = LayerColor::create(Color4B(20, 60, 100, 220), CARD_WIDTH, CARD_HEIGHT);
    _backOverlay->setPosition(Vec2::ZERO);
    addChild(_backOverlay);

    _bigNumberSprite = Sprite::create(_card.getNumberImage());
    if (_bigNumberSprite) {
        _bigNumberSprite->setPosition(Vec2(CARD_WIDTH / 2, CARD_HEIGHT / 2 - 10));
        addChild(_bigNumberSprite);
    }

    _smallNumberSprite = Sprite::create(_card.getSmallNumberImage());
    if (_smallNumberSprite) {
        _smallNumberSprite->setPosition(Vec2(26, CARD_HEIGHT - 36));
        addChild(_smallNumberSprite);
    }

    _suitSprite = Sprite::create(_card.getSuitImage());
    if (_suitSprite) {
        _suitSprite->setPosition(Vec2(CARD_WIDTH - 26, CARD_HEIGHT - 36));
        addChild(_suitSprite);
    }
}

void CardView::setCard(const Card& card) {
    _card = card;

    removeAllChildrenWithCleanup(true);
    _bgSprite = nullptr;
    _bigNumberSprite = nullptr;
    _smallNumberSprite = nullptr;
    _suitSprite = nullptr;
    _backOverlay = nullptr;

    loadImages();
    refreshDisplay();
}

void CardView::setFaceUp(bool faceUp) {
    _faceUp = faceUp;
    refreshDisplay();
}

void CardView::refreshDisplay() {
    if (_bigNumberSprite) _bigNumberSprite->setVisible(_faceUp);
    if (_smallNumberSprite) _smallNumberSprite->setVisible(_faceUp);
    if (_suitSprite) _suitSprite->setVisible(_faceUp);
    if (_backOverlay) _backOverlay->setVisible(!_faceUp);
}

void CardView::setHighlight(bool highlight) {
    runAction(highlight
        ? cocos2d::ScaleTo::create(0.1f, 1.05f)
        : cocos2d::ScaleTo::create(0.1f, 1.0f));
}
