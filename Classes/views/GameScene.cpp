#include "GameScene.h"
#include "../managers/GameManager.h"
#include <algorithm> // for std::remove

USING_NS_CC;

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) return false;

    // 1. 背景
    auto bg = LayerColor::create(Color4B(20, 80, 40, 255)); // 深绿背景
    this->addChild(bg);

    // 2. 卡牌层
    _cardsLayer = Node::create();
    this->addChild(_cardsLayer);

    // 3. 回退按钮 (UI)
    auto undoLabel = Label::createWithSystemFont("UNDO", "Arial", 48);
    auto undoItem = MenuItemLabel::create(undoLabel, CC_CALLBACK_0(GameScene::onUndoClicked, this));
    undoItem->setPosition(Vec2(Director::getInstance()->getVisibleSize().width - 100, 100));

    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 100);

    // 4. 初始化游戏
    initCards();
    layoutGame();

    return true;
}

void GameScene::initCards() {
    Size winSize = Director::getInstance()->getVisibleSize();

    // 生成52张牌
    for (int s = 0; s <= 3; s++) {
        for (int r = 1; r <= 13; r++) {
            auto model = CardModel::create((CardSuit)s, r);
            auto view = CardView::create(model);

            // 添加触摸监听 (最稳健的写法)
            auto listener = EventListenerTouchOneByOne::create();
            listener->setSwallowTouches(true);

            listener->onTouchBegan = [=](Touch* touch, Event* event) {
                auto target = static_cast<CardView*>(event->getCurrentTarget());
                if (!target->isVisible()) return false;

                // 转到节点内部坐标
                Vec2 localPos = target->convertToNodeSpace(touch->getLocation());
                Size s = target->getContentSize();
                Rect rect = Rect(0, 0, s.width, s.height); // (0,0)到(w,h)

                if (rect.containsPoint(localPos)) {
                    // 点击反馈动画
                    target->runAction(Sequence::create(
                        ScaleTo::create(0.05f, 1.1f),
                        ScaleTo::create(0.05f, 1.0f),
                        nullptr
                    ));
                    return true;
                }
                return false;
                };

            listener->onTouchEnded = [=](Touch* touch, Event* event) {
                auto target = static_cast<CardView*>(event->getCurrentTarget());
                this->onCardClicked(target);
                };

            _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, view);
            _cardsLayer->addChild(view);
            _allCards.pushBack(view);
        }
    }

    // 洗牌
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(_allCards.begin(), _allCards.end(), g);
}

void GameScene::layoutGame() {
    Size winSize = Director::getInstance()->getVisibleSize();
    int index = 0;

    // 清理容器
    _tableauPile.clear();
    _stockPile.clear();
    _wastePile.clear();

    // 1. 金字塔主牌区 (4行: 1,2,3,4)
    int rows = 4;
    float startY = winSize.height * 0.75f;
    float gapX = 160.0f; // 这里的间距根据你的卡牌宽度调整
    float gapY = 100.0f;

    for (int r = 0; r < rows; ++r) {
        float startX = winSize.width / 2 - (r * gapX / 2);
        for (int c = 0; c <= r; ++c) {
            if (index >= _allCards.size()) break;
            auto card = _allCards.at(index++);

            card->setPosition(Vec2(startX + c * gapX, startY - r * gapY));
            card->setLocalZOrder(r); // 下面的盖住上面的

            // 只有最后一行默认翻开
            bool isBottom = (r == rows - 1);
            card->getModel()->setFaceUp(isBottom);
            card->updateView();

            _tableauPile.push_back(card);
        }
    }

    // 2. 底牌区 (一张翻开)
    if (index < _allCards.size()) {
        auto card = _allCards.at(index++);
        card->setPosition(Vec2(winSize.width * 0.7f, 300));
        card->getModel()->setFaceUp(true);
        card->updateView();
        card->setLocalZOrder(100);
        _wastePile.push_back(card);
    }

    // 3. 备用堆 (剩下的全部背面)
    while (index < _allCards.size()) {
        auto card = _allCards.at(index++);
        card->setPosition(Vec2(winSize.width * 0.3f, 300));
        card->getModel()->setFaceUp(false);
        card->updateView();
        card->setLocalZOrder(0);
        _stockPile.push_back(card);
    }
}

CardView* GameScene::getTopWasteCard() {
    if (_wastePile.empty()) return nullptr;
    return _wastePile.back();
}

bool GameScene::isCardBlocked(CardView* card) {
    // 简单判定：是否有其他牌在我的下方(Y更小)且ZOrder更大，且水平距离很近
    for (auto other : _tableauPile) {
        if (other == card) continue;
        if (other->getPositionY() < card->getPositionY()) { // 在我下面
            if (std::abs(other->getPositionX() - card->getPositionX()) < 80) { // 水平重叠
                return true;
            }
        }
    }
    return false;
}

void GameScene::updateBoardStatus() {
    for (auto card : _tableauPile) {
        if (!card->getModel()->isFaceUp() && !isCardBlocked(card)) {
            card->getModel()->setFaceUp(true);
            // 翻转动画
            auto seq = Sequence::create(
                ScaleTo::create(0.1f, 0.0f, 1.0f),
                CallFunc::create([card]() { card->updateView(); }),
                ScaleTo::create(0.1f, 1.0f, 1.0f),
                nullptr
            );
            card->runAction(seq);
        }
    }

    checkGameOver();
}


void GameScene::executeMoveToWaste(CardView* card, bool isFromTableau) {
    // 1. 记录 Undo
    GameStep step;
    step.type = isFromTableau ? StepType::ELIMINATE_TABLEAU : StepType::DRAW_FROM_STOCK;
    step.cardView = card;
    step.startPos = card->getPosition();
    step.originalZOrder = card->getLocalZOrder();
    step.wasFaceUp = card->getModel()->isFaceUp(); // 只有备用堆翻牌时这个才重要
    step.coveredCard = getTopWasteCard();

    // 目标位置
    Vec2 targetPos = Vec2(Director::getInstance()->getVisibleSize().width * 0.7f, 300);
    if (step.coveredCard) targetPos = step.coveredCard->getPosition();
    step.endPos = targetPos;

    _historyStack.push_back(step);

    // 2. 移出原列表
    if (isFromTableau) {
        _tableauPile.erase(std::remove(_tableauPile.begin(), _tableauPile.end(), card), _tableauPile.end());
    }
    else {
        _stockPile.erase(std::remove(_stockPile.begin(), _stockPile.end(), card), _stockPile.end());
    }
    _wastePile.push_back(card);

    // 3. 动画
    int maxZ = 0;
    for (auto c : _allCards) maxZ = std::max(maxZ, c->getLocalZOrder());
    card->setLocalZOrder(maxZ + 10); // 确保在最上层

    if (!card->getModel()->isFaceUp()) {
        card->getModel()->setFaceUp(true);
        card->updateView();
    }

    card->runAction(MoveTo::create(0.2f, targetPos));
    if (isFromTableau) {
        // 创建一个内置的爆炸粒子
        auto particle = ParticleExplosion::create();
        particle->setPosition(card->getPosition()); // 在牌原来的位置爆炸
        particle->setLife(0.5f); // 缩短生命周期
        particle->setSpeed(100);
        particle->setScale(0.5f);
        particle->setTexture(Director::getInstance()->getTextureCache()->addImage("CloseNormal.png")); // 用个现成的图做粒子纹理，或者不设texture用默认方块
        particle->setAutoRemoveOnFinish(true); // 播完自动销毁
        this->addChild(particle, 200);
    }

    // 4. 刷新状态
    if (isFromTableau) {
        this->scheduleOnce([this](float) {
            this->updateBoardStatus();
            }, 0.25f, "update_status");
    }
}

void GameScene::onStockClicked() {
    if (_stockPile.empty()) return;
    auto card = _stockPile.back();
    executeMoveToWaste(card, false);

    this->scheduleOnce([this](float) {
        this->checkGameOver();
        }, 0.3f, "check_game_over_stock");


}



void GameScene::onCardClicked(CardView* view) {
    // 1. 检查备用堆
    bool isStock = false;
    for (auto c : _stockPile) if (c == view) isStock = true;
    if (isStock) {
        onStockClicked();
        return;
    }

    // 2. 检查主牌区
    bool isTableau = false;
    for (auto c : _tableauPile) if (c == view) isTableau = true;
    if (!isTableau) return;

    // 规则：背面不能点
    if (!view->getModel()->isFaceUp()) return;

    // 规则：匹配 +/- 1
    CardView* topWaste = getTopWasteCard();
    if (!topWaste) return;

    int r1 = view->getModel()->getRank();
    int r2 = topWaste->getModel()->getRank();

    if (GameManager::getInstance()->canEliminate(r1, r2)) {
        executeMoveToWaste(view, true);
    }
    else {
        // 匹配失败抖动
        view->runAction(Sequence::create(
            MoveBy::create(0.05f, Vec2(10, 0)),
            MoveBy::create(0.05f, Vec2(-20, 0)),
            MoveBy::create(0.05f, Vec2(10, 0)),
            nullptr
        ));
    }
}

void GameScene::onUndoClicked() {
    if (_historyStack.empty()) return;

    // 获取最后一步
    GameStep step = _historyStack.back();
    _historyStack.pop_back();

    CardView* card = step.cardView;

    // 1. 恢复位置
    auto moveBack = MoveTo::create(0.2f, step.startPos);

    // 2. 恢复ZOrder (动画结束后)
    auto finish = CallFunc::create([=]() {
        card->setLocalZOrder(step.originalZOrder);
        });

    // 3. 恢复翻面状态 (如果是从备用堆翻出来的，要盖回去)
    if (step.type == StepType::DRAW_FROM_STOCK) {
        card->getModel()->setFaceUp(false);
        card->updateView();
    }

    card->runAction(Sequence::create(moveBack, finish, nullptr));

    // 4. 数据归位
    _wastePile.pop_back(); // 从废弃堆拿走
    if (step.type == StepType::ELIMINATE_TABLEAU) {
        _tableauPile.push_back(card);
    }
    else {
        _stockPile.push_back(card);
    }




}


bool GameScene::checkGameOver() {
    // 1. 检查是否获胜 (主牌区空了)
    if (_tableauPile.empty()) {
        showResultLayer(true);
        return true;
    }

    // 2. 检查是否输了
    // 条件：备用牌堆空了
    if (_stockPile.empty()) {
        CardView* topWaste = getTopWasteCard();
        if (!topWaste) return false; // 防御代码

        int wasteRank = topWaste->getModel()->getRank();
        bool hasMove = false;

        // 遍历主牌区，看有没有能消除的牌
        for (auto card : _tableauPile) {
            // 只有翻开的牌才有资格匹配
            if (card->getModel()->isFaceUp()) {
                if (GameManager::getInstance()->canEliminate(card->getModel()->getRank(), wasteRank)) {
                    hasMove = true;
                    break;
                }
            }
        }

        // 如果没有可行步数，判定失败
        if (!hasMove) {
            showResultLayer(false);
            return true;
        }
    }

    return false;
}


















void GameScene::showResultLayer(bool isWin) {
    Size winSize = Director::getInstance()->getVisibleSize();

    // 1. 半透明遮罩 (挡住后面的操作)
    auto layer = LayerColor::create(Color4B(0, 0, 0, 180));
    this->addChild(layer, 200); // 层级要在最上面

    // 2. 触摸吞噬 (防止点穿到后面的牌)
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [](Touch* t, Event* e) { return true; };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, layer);

    // 3. 标题文字
    std::string titleStr = isWin ? "YOU WIN!" : "GAME OVER";
    auto label = Label::createWithSystemFont(titleStr, "Arial", 96);
    label->setPosition(winSize.width / 2, winSize.height * 0.6f);
    label->setColor(isWin ? Color3B::YELLOW : Color3B::RED);
    layer->addChild(label);

    // 4. 重玩按钮
    auto restartLabel = Label::createWithSystemFont("Play Again", "Arial", 64);
    auto restartItem = MenuItemLabel::create(restartLabel, [=](Ref* sender) {
        // 重新加载当前场景
        auto newScene = GameScene::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5f, newScene));
        });

    auto menu = Menu::create(restartItem, nullptr);
    menu->setPosition(winSize.width / 2, winSize.height * 0.4f);
    layer->addChild(menu);

    // 简单的弹出动画
    layer->setScale(0.1f);
    layer->runAction(EaseBackOut::create(ScaleTo::create(0.3f, 1.0f)));
}