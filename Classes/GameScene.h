#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "GameModel.h"
#include "CardView.h"

// 控制器层，负责触摸分发、动画编排、视图刷新。
// 组合 GameModel，通过公开接口操作状态，再更新 CardView。
// 四层节点从下到上：table → hand → spare → ui。

class GameScene : public cocos2d::Scene {
public:
    static GameScene* create();
    virtual bool init() override;

private:
    static const float DESIGN_W;
    static const float DESIGN_H;
    static const float COL_X[];
    static const float TABLE_BASE_Y;
    static const float TABLE_OFFSET;
    static const float HAND_Y;
    static const float HAND_ACTIVE_Y;
    static const float HAND_ACTIVE_X;
    static const float HAND_CARD_SPACING;
    static const float SPARE_X;
    static const float SPARE_Y;

    GameModel _model;
    bool _isAnimating = false;

    cocos2d::Node* _tableLayer = nullptr;
    cocos2d::Node* _handLayer = nullptr;
    cocos2d::Node* _spareLayer = nullptr;
    cocos2d::Node* _uiLayer = nullptr;

    std::vector<CardView*> _tableViews[GameModel::COLUMN_COUNT];
    std::vector<CardView*> _handViews;

    cocos2d::Label* _spareCountLabel = nullptr;
    cocos2d::Label* _winLabel = nullptr;
    cocos2d::MenuItemSprite* _undoButton = nullptr;

    void buildTable();
    void buildHandPile();
    void buildSparePile();
    void buildUI();

    void rebuildColumn(int col);
    void rebuildHand();
    void refreshSpareUI();
    void refreshUndoUI();

    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);

    void onTableCard(CardView* cv, int col, int idx);
    void onHandCard(CardView* cv, int idx);
    void onSparePile();
    void onUndo();

    cocos2d::Vec2 getHandCardPosition(int index) const;
    bool isPointInCard(const cocos2d::Vec2& point, CardView* cv) const;
    void checkWin();
};

#endif
