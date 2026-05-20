#include "GameModel.h"
#include <algorithm>
#include <random>
#include <ctime>

void GameModel::initGame() {
    for (int i = 0; i < COLUMN_COUNT; i++) {
        _columns[i].clear();
        _faceUp[i].clear();
    }
    _handPile.clear();
    _sparePile.clear();
    while (!_undoStack.empty()) _undoStack.pop();

    std::vector<Card> deck;
    for (int s = 0; s < 4; s++) {
        for (int r = 1; r <= 13; r++) {
            deck.emplace_back(static_cast<Suit>(s), static_cast<Rank>(r));
        }
    }
    shuffleDeck(deck);

    int idx = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < COLUMN_COUNT; j++) {
            _columns[j].push_back(deck[idx]);
            _faceUp[j].push_back(false);
            idx++;
        }
    }
    for (int j = 0; j < COLUMN_COUNT; j++) {
        flipTopCard(j);
    }

    _handPile.push_back(deck[idx++]);

    while (idx < 52) {
        _sparePile.push_back(deck[idx++]);
    }
}

void GameModel::shuffleDeck(std::vector<Card>& deck) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    for (int i = (int)deck.size() - 1; i > 0; i--) {
        int j = std::rand() % (i + 1);
        std::swap(deck[i], deck[j]);
    }
}

void GameModel::flipTopCard(int col) {
    if (!_columns[col].empty()) {
        _faceUp[col].back() = true;
    }
}

const std::deque<Card>& GameModel::getColumn(int col) const {
    return _columns[col];
}

int GameModel::getColumnSize(int col) const {
    return (int)_columns[col].size();
}

bool GameModel::isFaceUp(int col, int index) const {
    return _faceUp[col][index];
}

Card GameModel::getCardAt(int col, int index) const {
    return _columns[col][index];
}

void GameModel::removeCardFromColumn(int col, int index) {
    _columns[col].erase(_columns[col].begin() + index);
    _faceUp[col].erase(_faceUp[col].begin() + index);
    flipTopCard(col);
}

void GameModel::returnCardToColumn(const Card& card, int col, int index) {
    _columns[col].insert(_columns[col].begin() + index, card);
    _faceUp[col].insert(_faceUp[col].begin() + index, true);
    if (index > 0) {
        _faceUp[col][index - 1] = false;
    }
}

const std::vector<Card>& GameModel::getHandPile() const {
    return _handPile;
}

int GameModel::getHandSize() const {
    return (int)_handPile.size();
}

Card GameModel::getTopHandCard() const {
    return _handPile.empty() ? Card() : _handPile.back();
}

void GameModel::addToHand(const Card& card) {
    _handPile.push_back(card);
}

void GameModel::replaceTopHand(const Card& card) {
    _handPile.back() = card;
}

Card GameModel::popFromHand() {
    Card c = _handPile.back();
    _handPile.pop_back();
    return c;
}

bool GameModel::isTopHandCard(int index) const {
    return index == (int)_handPile.size() - 1;
}

void GameModel::insertToHandAt(int index, const Card& card) {
    _handPile.insert(_handPile.begin() + index, card);
}

void GameModel::bringToTop(int handIndex) {
    Card c = _handPile[handIndex];
    _handPile.erase(_handPile.begin() + handIndex);
    _handPile.push_back(c);
}

int GameModel::getSpareCount() const {
    return (int)_sparePile.size();
}

Card GameModel::drawFromSpare() {
    Card c = _sparePile.front();
    _sparePile.pop_front();
    return c;
}

void GameModel::returnToSpare(const Card& card) {
    _sparePile.push_front(card);
}

void GameModel::pushUndo(const MoveRecord& record) {
    _undoStack.push(record);
}

MoveRecord GameModel::popUndo() {
    MoveRecord r = _undoStack.top();
    _undoStack.pop();
    return r;
}

bool GameModel::canUndo() const {
    return !_undoStack.empty();
}
