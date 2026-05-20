#include "Card.h"

bool Card::canMatchWith(const Card& other) const {
    int diff = abs(static_cast<int>(rank) - static_cast<int>(other.rank));
    return diff == 1;
}

bool Card::isRed() const {
    return suit == Suit::Heart || suit == Suit::Diamond;
}

std::string Card::getNumberImage() const {
    static const char* rankNames[] = {
        "", "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };
    const char* color = isRed() ? "red" : "black";
    return cocos2d::StringUtils::format(
        "res/number/big_%s_%s.png", color, rankNames[(int)rank]);
}

std::string Card::getSmallNumberImage() const {
    static const char* rankNames[] = {
        "", "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };
    const char* color = isRed() ? "red" : "black";
    return cocos2d::StringUtils::format(
        "res/number/small_%s_%s.png", color, rankNames[(int)rank]);
}

std::string Card::getSuitImage() const {
    static const char* suitNames[] = {"spade", "heart", "club", "diamond"};
    return cocos2d::StringUtils::format(
        "res/suits/%s.png", suitNames[(int)suit]);
}

bool Card::operator==(const Card& other) const {
    return suit == other.suit && rank == other.rank;
}
