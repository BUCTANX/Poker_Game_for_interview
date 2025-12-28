#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "../models/CardModel.h"
#include "../models/GameStep.h" // 刚才定义的结构体
#include "CardView.h"

#include <vector>

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    virtual bool init();
    CREATE_FUNC(GameScene);

    // 交互回调
    void onCardClicked(CardView* view); // 卡牌被点击
    void onStockClicked();              // 备用牌堆被点击
    void onUndoClicked();               // 回退按钮被点击

private:
    // --- 初始化辅助 ---
    void initCards();  // 初始化生成52张牌
    void layoutGame(); // 布局发牌

    // --- 游戏逻辑辅助 ---
    // 检查某张牌是否被上面的牌遮挡 (主牌区逻辑)
    bool isCardBlocked(CardView* card);
    // 刷新所有牌的可点击状态 (变灰或者不能点)
    void updateBoardStatus();

    // --- 容器 ---
    cocos2d::Vector<CardView*> _allCards;     // 所有的牌对象池

    // 1. 备用牌堆 (Stock) - 左下角
    std::vector<CardView*> _stockPile;

    // 2. 底牌堆/废弃堆 (Waste) - 右下角 (这里我们需要记录堆叠顺序，因为回退时要拿走最上面的)
    std::vector<CardView*> _wastePile;

    // 3. 主牌区 (Tableau) - 中间金字塔
    std::vector<CardView*> _tableauPile;

    // --- 历史记录 (用于回退) ---
    std::vector<GameStep> _historyStack;

    // --- UI 节点 ---
    cocos2d::Node* _cardsLayer; // 专门放牌的层，方便管理ZOrder
    cocos2d::MenuItemImage* _undoBtn; // 回退按钮

    CardView* getTopWasteCard();
    void executeMoveToWaste(CardView* card, bool isFromTableau);
    bool checkGameOver(); // 检测是否游戏结束（输/赢）
    void showResultLayer(bool isWin); // 显示结算弹窗

};

#endif
