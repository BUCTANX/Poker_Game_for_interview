#pragma once
#ifndef __GAME_MANAGER_H__
#define __GAME_MANAGER_H__

#include "cocos2d.h"

// 游戏规则管理器
class GameManager {
public:
    static GameManager* getInstance();

    // 规则核心：判断两张牌是否符合“数值大或小1”的消除规则
    // rank1: 手牌区顶部牌的点数
    // rank2: 点击的牌的点数
    bool canEliminate(int rank1, int rank2);

private:
    GameManager() {} // 私有构造
    static GameManager* _instance;
};

#endif // __GAME_MANAGER_H__