#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"
#include <string>

// 1. 定义花色枚举
enum class CardSuit {
    SPADE = 0,   // 黑桃
    HEART,       // 红桃
    CLUB,        // 梅花
    DIAMOND,     // 方块
    NONE         // 用于占位或错误检查
};

// 2. 定义卡牌数据类
class CardModel : public cocos2d::Ref {
public:
    // 静态工厂方法
    static CardModel* create(CardSuit suit, int rank);

    // 初始化方法
    bool init(CardSuit suit, int rank);

    // --- Getters (获取数据) ---
    CardSuit getSuit() const { return _suit; }
    int getRank() const { return _rank; }

    // 获取点数的字符串表示 (1->"A", 13->"K")
    std::string getRankString() const;

    // 获取花色的颜色 ("red" 或 "black")
    std::string getColorString() const;

    // --- 资源路径获取 ---
    // 获取数字图片名 (例如: small_red_K.png)
    std::string getNumberImageName(bool isBig = false) const;

    // 获取花色图片名 (例如: spade.png)
    std::string getSuitImageName() const;

    // --- 状态控制 ---
    bool isFaceUp() const { return _isFaceUp; }
    void setFaceUp(bool val) { _isFaceUp = val; }

private:
    CardSuit _suit;
    int _rank;      // 1-13
    bool _isFaceUp; // 是否正面朝上
};

#endif // __CARD_MODEL_H__