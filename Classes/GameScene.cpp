#include "GameScene.h"
#include "SimpleAudioEngine.h"

USING_NS_CC;

const float GameScene::DESIGN_W = 1080;
const float GameScene::DESIGN_H = 2080;
const float GameScene::COL_X[] = { 225, 540, 855 };
const float GameScene::TABLE_BASE_Y = 850;
const float GameScene::TABLE_OFFSET = 45;
const float GameScene::HAND_Y = 160;
const float GameScene::HAND_ACTIVE_Y = 280;
const float GameScene::HAND_ACTIVE_X = 960;
const float GameScene::HAND_CARD_SPACING = 130;
const float GameScene::SPARE_X = 900;
const float GameScene::SPARE_Y = 1750;

GameScene* GameScene::create() {
    auto p = new GameScene();
    if (p && p->init()) {
        p->autorelease();
        return p;
    }
    CC_SAFE_DELETE(p);
    return nullptr;
}

bool GameScene::init() {
    if (!Scene::init()) return false;

    auto visibleSize = Director::getInstance()->getVisibleSize();

    _model.initGame();

    _tableLayer = Node::create();   addChild(_tableLayer);
    _handLayer  = Node::create();   addChild(_handLayer);
    _spareLayer = Node::create();   addChild(_spareLayer);
    _uiLayer    = Node::create();   addChild(_uiLayer);

    buildTable();
    buildHandPile();
    buildSparePile();
    buildUI();

    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = CC_CALLBACK_2(GameScene::onTouchBegan, this);
    listener->setSwallowTouches(true);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void GameScene::buildTable() {
    for (int col = 0; col < GameModel::COLUMN_COUNT; col++) {
        rebuildColumn(col);
    }
}

void GameScene::rebuildColumn(int col) {
    for (auto* cv : _tableViews[col]) {
        cv->removeFromParent();
    }
    _tableViews[col].clear();

    int n = _model.getColumnSize(col);
    for (int i = 0; i < n; i++) {
        auto cv = CardView::create(_model.getCardAt(col, i));
        cv->setFaceUp(_model.isFaceUp(col, i));
        float x = COL_X[col];
        float y = TABLE_BASE_Y + i * TABLE_OFFSET;
        cv->setPosition(Vec2(x, y));
        _tableLayer->addChild(cv);
        _tableViews[col].push_back(cv);
    }
}

Vec2 GameScene::getHandCardPosition(int index) const {
    int n = _model.getHandSize();
    int topIdx = n - 1;
    float spacing = HAND_CARD_SPACING;
    if (n > 1) {
        float maxWidth = HAND_ACTIVE_X - 150;
        float idealSpacing = maxWidth / (n - 1);
        spacing = MIN(HAND_CARD_SPACING, MAX(60.0f, idealSpacing));
    }
    float x = HAND_ACTIVE_X - (topIdx - index) * spacing;
    float y = (index == topIdx) ? HAND_ACTIVE_Y : HAND_Y;
    return Vec2(x, y);
}

void GameScene::buildHandPile() {
    rebuildHand();
}

void GameScene::rebuildHand() {
    for (auto* cv : _handViews) {
        cv->removeFromParent();
    }
    _handViews.clear();

    const auto& cards = _model.getHandPile();
    int n = (int)cards.size();
    for (int i = 0; i < n; i++) {
        auto cv = CardView::create(cards[i]);
        cv->setFaceUp(true);
        Vec2 pos = getHandCardPosition(i);
        cv->setPosition(pos);
        if (i == n - 1) {
            cv->setScale(1.1f);
        }
        _handLayer->addChild(cv);
        _handViews.push_back(cv);
    }
}

void GameScene::buildSparePile() {
    refreshSpareUI();
}

void GameScene::refreshSpareUI() {
    _spareLayer->removeAllChildrenWithCleanup(true);
    _spareCountLabel = nullptr;

    int count = _model.getSpareCount();
    if (count > 0) {
        auto cv = CardView::create(Card(Suit::Spade, Rank::A));
        cv->setFaceUp(false);
        cv->setPosition(Vec2(SPARE_X, SPARE_Y));
        _spareLayer->addChild(cv);
    }

    _spareCountLabel = Label::createWithSystemFont(
        StringUtils::format("Spare: %d", count),
        "Arial", 28);
    _spareCountLabel->setPosition(Vec2(SPARE_X, SPARE_Y - 180));
    _spareLayer->addChild(_spareCountLabel);
}

void GameScene::buildUI() {
    auto undoNormal = Sprite::create("CloseNormal.png");
    auto undoSelected = Sprite::create("CloseSelected.png");
    _undoButton = MenuItemSprite::create(undoNormal, undoSelected,
        [this](Ref*) { onUndo(); });
    _undoButton->setPosition(Vec2(100, DESIGN_H - 100));

    auto menu = Menu::create(_undoButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    _uiLayer->addChild(menu);

    auto label = Label::createWithSystemFont("Undo", "Arial", 24);
    label->setPosition(Vec2(100, DESIGN_H - 150));
    _uiLayer->addChild(label);

    refreshUndoUI();
}

void GameScene::refreshUndoUI() {
    _undoButton->setEnabled(_model.canUndo());
}

bool GameScene::onTouchBegan(Touch* touch, Event* event) {
    if (_isAnimating) return true;

    Vec2 pos = touch->getLocation();

    if (_model.getSpareCount() > 0) {
        Rect spareRect(SPARE_X - CardView::CARD_WIDTH / 2,
                       SPARE_Y - CardView::CARD_HEIGHT / 2,
                       CardView::CARD_WIDTH,
                       CardView::CARD_HEIGHT);
        if (spareRect.containsPoint(pos)) {
            onSparePile();
            return true;
        }
    }

    for (int i = (int)_handViews.size() - 1; i >= 0; i--) {
        if (isPointInCard(pos, _handViews[i])) {
            onHandCard(_handViews[i], i);
            return true;
        }
    }

    for (int col = 0; col < GameModel::COLUMN_COUNT; col++) {
        auto& views = _tableViews[col];
        if (views.empty()) continue;
        int idx = (int)views.size() - 1;
        auto cv = views[idx];
        if (cv->isFaceUp() && isPointInCard(pos, cv)) {
            onTableCard(cv, col, idx);
            return true;
        }
    }

    return true;
}

bool GameScene::isPointInCard(const Vec2& point, CardView* cv) const {
    Vec2 pos = cv->getPosition();
    float halfW = CardView::CARD_WIDTH / 2;
    float halfH = CardView::CARD_HEIGHT / 2;
    return (point.x >= pos.x - halfW && point.x <= pos.x + halfW &&
            point.y >= pos.y - halfH && point.y <= pos.y + halfH);
}

void GameScene::onTableCard(CardView* cv, int col, int idx) {
    Card clicked = _model.getCardAt(col, idx);
    Card topHand = _model.getTopHandCard();

    if (!clicked.canMatchWith(topHand)) {
        auto shake = Sequence::create(
            MoveBy::create(0.05f, Vec2(8, 0)),
            MoveBy::create(0.05f, Vec2(-16, 0)),
            MoveBy::create(0.05f, Vec2(8, 0)),
            nullptr);
        cv->runAction(shake);
        return;
    }

    MoveRecord rec;
    rec.type = MoveRecord::Type::MatchFromTable;
    rec.card = clicked;
    rec.previousTopHand = topHand;
    rec.fromColumn = col;
    rec.fromIndex = idx;

    _model.removeCardFromColumn(col, idx);
    _tableViews[col].erase(_tableViews[col].begin() + idx);
    _model.replaceTopHand(clicked);

    _isAnimating = true;
    Vec2 target = getHandCardPosition(_model.getHandSize() - 1);

    cv->retain();
    cv->removeFromParent();
    _handLayer->addChild(cv);
    cv->release();

    cv->runAction(Sequence::create(
        MoveTo::create(0.3f, target),
        CallFunc::create([this, cv, col, rec]() {
            cv->removeFromParent();
            rebuildColumn(col);
            rebuildHand();
            _model.pushUndo(rec);
            refreshUndoUI();
            _isAnimating = false;
            checkWin();
        }),
        nullptr));
}

void GameScene::onHandCard(CardView* cv, int idx) {
    if (_model.isTopHandCard(idx)) return;

    MoveRecord rec;
    rec.type = MoveRecord::Type::BringToTop;
    rec.card = _model.getHandPile()[idx];
    rec.fromHandIndex = idx;

    _model.bringToTop(idx);

    _isAnimating = true;
    int handSize = _model.getHandSize();
    Vec2 target = getHandCardPosition(handSize - 1);

    cv->runAction(Sequence::create(
        MoveTo::create(0.25f, target),
        CallFunc::create([this, rec]() {
            rebuildHand();
            _model.pushUndo(rec);
            refreshUndoUI();
            _isAnimating = false;
        }),
        nullptr));
}

void GameScene::onSparePile() {
    if (_model.getSpareCount() == 0) return;

    Card drawn = _model.drawFromSpare();

    MoveRecord rec;
    rec.type = MoveRecord::Type::DrawFromSpare;
    rec.card = drawn;

    _model.addToHand(drawn);

    _isAnimating = true;

    refreshSpareUI();
    rebuildHand();

    CardView* newCard = _handViews.back();
    Vec2 target = newCard->getPosition();
    newCard->setPosition(Vec2(SPARE_X, SPARE_Y));
    if (_model.isTopHandCard(_model.getHandSize() - 1)) {
        newCard->setScale(1.1f);
    }

    newCard->runAction(Sequence::create(
        MoveTo::create(0.3f, target),
        CallFunc::create([this, rec]() {
            _model.pushUndo(rec);
            refreshUndoUI();
            _isAnimating = false;
        }),
        nullptr));
}

void GameScene::onUndo() {
    if (!_model.canUndo() || _isAnimating) return;

    MoveRecord rec = _model.popUndo();
    _isAnimating = true;

    switch (rec.type) {
        case MoveRecord::Type::MatchFromTable: {
            _model.replaceTopHand(rec.previousTopHand);
            _model.returnCardToColumn(rec.card, rec.fromColumn, rec.fromIndex);

            Vec2 start = getHandCardPosition(_model.getHandSize() - 1);
            rebuildHand();

            Vec2 end(COL_X[rec.fromColumn],
                     TABLE_BASE_Y + rec.fromIndex * TABLE_OFFSET);

            auto flyCard = CardView::create(rec.card);
            flyCard->setFaceUp(true);
            flyCard->setPosition(start);
            _tableLayer->addChild(flyCard);

            flyCard->runAction(Sequence::create(
                MoveTo::create(0.3f, end),
                CallFunc::create([this, flyCard, col = rec.fromColumn]() {
                    flyCard->removeFromParent();
                    rebuildColumn(col);
                    rebuildHand();
                    refreshUndoUI();
                    checkWin();
                    _isAnimating = false;
                }),
                nullptr));
            break;
        }

        case MoveRecord::Type::BringToTop: {
            Card popped = _model.popFromHand();
            _model.insertToHandAt(rec.fromHandIndex, popped);

            rebuildHand();
            refreshUndoUI();
            checkWin();
            _isAnimating = false;
            break;
        }

        case MoveRecord::Type::DrawFromSpare: {
            _model.popFromHand();
            _model.returnToSpare(rec.card);

            rebuildHand();
            refreshSpareUI();
            refreshUndoUI();
            checkWin();
            _isAnimating = false;
            break;
        }
    }
}

void GameScene::checkWin() {
    bool empty = true;
    for (int i = 0; i < GameModel::COLUMN_COUNT; i++) {
        if (_model.getColumnSize(i) > 0) {
            empty = false;
            break;
        }
    }
    if (empty && !_winLabel) {
        _winLabel = Label::createWithSystemFont("You Win!", "Arial", 64);
        _winLabel->setPosition(Vec2(DESIGN_W / 2, DESIGN_H / 2));
        _winLabel->setTextColor(Color4B::YELLOW);
        _uiLayer->addChild(_winLabel);
    } else if (!empty && _winLabel) {
        _winLabel->removeFromParent();
        _winLabel = nullptr;
    }
}
