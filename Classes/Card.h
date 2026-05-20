#ifndef __CARD_H__
#define __CARD_H__

#include "cocos2d.h"

enum class Suit {
    Spade = 0,
    Heart,
    Club,
    Diamond
};

enum class Rank {
    A = 1, Two, Three, Four, Five, Six, Seven,
    Eight, Nine, Ten, J, Q, K
};

struct Card {
    Suit suit;
    Rank rank;

    Card() : suit(Suit::Spade), rank(Rank::A) {}
    Card(Suit s, Rank r) : suit(s), rank(r) {}

    // 匹配规则：点数差为 1 即可，无花色限制
    bool canMatchWith(const Card& other) const;
    bool isRed() const;

    // 图片路径由文件名约定驱动：res/number/{big|small}_{color}_{rank}.png
    std::string getNumberImage() const;
    std::string getSmallNumberImage() const;
    std::string getSuitImage() const;

    bool operator==(const Card& other) const;
};

#endif
