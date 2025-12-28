#pragma once
#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
// 这里假设你的目录结构已经配好，如果报错，请尝试 #include "../models/CardModel.h"
#include "../models/CardModel.h"

class CardView : public cocos2d::Node {
public:
    // 静态创建方法
    static CardView* create(CardModel* model);

    // 初始化
    bool init(CardModel* model);

    // 刷新视图（根据正反面状态切换显示）
    void updateView();

    // 获取数据模型
    CardModel* getModel() const { return _model; }

protected:
    // 析构函数（用于释放 retain 的对象）
    virtual ~CardView();

private:
    CardModel* _model;          // 数据模型

    cocos2d::Sprite* _bg;       // 牌面背景 (正面底板)
    cocos2d::Sprite* _back;     // 牌背 (背面图)

    // 牌面上的元素 (用于后续可能的颜色控制)
    cocos2d::Sprite* _topNum;   // 左上角数字
    cocos2d::Sprite* _topSuit;  // 左上角花色
    cocos2d::Sprite* _mainSuit; // 中间大花色
};

#endif // __CARD_VIEW_H__