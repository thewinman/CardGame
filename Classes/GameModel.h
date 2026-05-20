#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include "Card.h"
#include "MoveRecord.h"
#include <vector>
#include <stack>
#include <deque>

// 逻辑层，管理游戏全部状态，纯 C++ STL，不依赖 cocos2d。
// 桌面牌用 deque（需中间插入），翻面状态用 deque<bool> 并行跟踪。
// 手牌用 vector（随机访问频繁），备用牌用 deque（FIFO），撤销用 stack（LIFO）。
// 公共接口返回 Card 值拷贝，防止外部修改内部状态。

class GameModel {
public:
    static const int COLUMN_COUNT = 3;

    GameModel() = default;

    void initGame();

    const std::deque<Card>& getColumn(int col) const;
    int getColumnSize(int col) const;
    bool isFaceUp(int col, int index) const;
    Card getCardAt(int col, int index) const;
    void removeCardFromColumn(int col, int index);
    void returnCardToColumn(const Card& card, int col, int index);

    const std::vector<Card>& getHandPile() const;
    int getHandSize() const;
    Card getTopHandCard() const;
    void addToHand(const Card& card);
    void replaceTopHand(const Card& card);
    Card popFromHand();
    void insertToHandAt(int index, const Card& card);
    void bringToTop(int handIndex);
    bool isTopHandCard(int index) const;

    int getSpareCount() const;
    Card drawFromSpare();
    void returnToSpare(const Card& card);

    void pushUndo(const MoveRecord& record);
    MoveRecord popUndo();
    bool canUndo() const;

private:
    std::deque<Card> _columns[COLUMN_COUNT];
    std::deque<bool> _faceUp[COLUMN_COUNT];
    std::vector<Card> _handPile;
    std::deque<Card> _sparePile;
    std::stack<MoveRecord> _undoStack;

    void shuffleDeck(std::vector<Card>& deck);
    void flipTopCard(int col);
};

#endif
