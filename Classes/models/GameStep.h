#pragma once
#ifndef __GAME_STEP_H__
#define __GAME_STEP_H__

#include "cocos2d.h"
#include "CardModel.h"
#include "../views/CardView.h"

// 定义操作类型
enum class StepType {
    DRAW_FROM_STOCK, // 从备用牌堆翻牌
    ELIMINATE_TABLEAU // 从主牌区消除
};

// 记录单步操作的数据结构
struct GameStep {
    StepType type;          // 操作类型
    CardView* cardView;     // 被操作的这张牌（也就是飞向废弃堆的那张）
    cocos2d::Vec2 startPos; // 它飞之前的位置
    cocos2d::Vec2 endPos;   // 它飞之后的位置 (通常是废弃堆顶部)
    int originalZOrder;     // 原来的层级
    CardView* coveredCard;  // 这一步操作覆盖了下面哪张牌 (用于回退时还原)
    bool wasFaceUp;         // 操作前是不是正面（主要用于主牌区翻牌逻辑的回退）
};

#endif