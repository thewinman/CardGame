#ifndef __MOVE_RECORD_H__
#define __MOVE_RECORD_H__

#include "Card.h"

// 撤销操作记录。每种操作类型记录的信息不同，
// 这里用一个结构体包含所有字段，避免继承体系的复杂性。
struct MoveRecord {
    enum class Type {
        MatchFromTable,     // 桌面牌匹配到手牌顶
        BringToTop,         // 手牌内部翻牌到顶部
        DrawFromSpare       // 从备用牌堆抽牌
    };

    Type type;

    Card card;                  // 被移动的牌
    Card previousTopHand;       // MatchFromTable: 移动前的手牌顶牌
    int fromColumn = 0;         // MatchFromTable: 列索引
    int fromIndex = 0;          // MatchFromTable: 在该列中的索引
    int fromHandIndex = 0;      // BringToTop: 在手牌中的原索引
};

#endif
