#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "Card.h"

using namespace cocos2d;

// 视图层：CardView
// 只负责单张卡牌的视觉呈现，不含游戏规则。
// 卡牌用多个 Sprite 拼合（背景+数字+花色），
// 通过 setVisible 控制正反切换，不替换纹理。

class CardView : public Node {
public:
    static const float CARD_WIDTH;
    static const float CARD_HEIGHT;

    static CardView* create(const Card& card);
    bool init(const Card& card);

    const Card& getCard() const { return _card; }
    void setCard(const Card& card);

    bool isFaceUp() const { return _faceUp; }
    void setFaceUp(bool faceUp);

    void setHighlight(bool highlight);

private:
    Card _card;
    bool _faceUp = true;

    Sprite* _bgSprite = nullptr;
    Sprite* _bigNumberSprite = nullptr;
    Sprite* _smallNumberSprite = nullptr;
    Sprite* _suitSprite = nullptr;
    LayerColor* _backOverlay = nullptr;

    void loadImages();
    void refreshDisplay();
};

#endif
