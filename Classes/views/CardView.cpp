#include "CardView.h"

USING_NS_CC;

CardView::~CardView() {
    CC_SAFE_RELEASE(_model);
}

CardView* CardView::create(CardModel* model) {
    CardView* view = new (std::nothrow) CardView();
    if (view && view->init(model)) {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool CardView::init(CardModel* model) {
    if (!Node::init()) return false;

    _model = model;
    _model->retain();

    // 1. 加载底板
    // 请确保 Resources 下有 card_general.png，如果没有，随便找个图或者色块代替
    _bg = Sprite::create("card_general.png");

    if (!_bg) {
        // 容错：没图就画个白块
        _bg = Sprite::create();
        _bg->setTextureRect(Rect(0, 0, 140, 190)); // 随便给个尺寸
        _bg->setColor(Color3B::WHITE);
    }
    this->addChild(_bg);

    // 【关键】设置 CardView 自身大小，确保能响应点击
    Size size = _bg->getContentSize();
    this->setContentSize(size);

    // 【关键】底板居中
    _bg->setPosition(size.width / 2, size.height / 2);

    // 2. 左上角数字
    std::string numPath = "number/" + _model->getNumberImageName(false);
    _topNum = Sprite::create(numPath);
    if (_topNum) {
        _topNum->setAnchorPoint(Vec2(0.5f, 1.0f));
        // 位置基于 _bg 计算，或者基于 this (因为 _bg 居中了，如果不加到 _bg 上，坐标要换算)
        // 简单做法：加到 _bg 上，坐标系就是 _bg 的 (0,0 在左下角)
        _topNum->setPosition(Vec2(25, size.height - 15));
        _bg->addChild(_topNum);
    }

    // 3. 左上角花色
    std::string suitPath = "suits/" + _model->getSuitImageName();
    _topSuit = Sprite::create(suitPath);
    if (_topSuit) {
        _topSuit->setScale(0.5f);
        _topSuit->setAnchorPoint(Vec2(0.5f, 1.0f));
        if (_topNum) {
            _topSuit->setPosition(Vec2(_topNum->getPositionX(),
                _topNum->getPositionY() - _topNum->getContentSize().height - 5));
        }
        else {
            _topSuit->setPosition(Vec2(25, size.height - 50));
        }
        _bg->addChild(_topSuit);
    }

    // 4. 右下角数字 (旋转)
    if (_topNum) {
        auto botNum = Sprite::create(numPath);
        botNum->setAnchorPoint(Vec2(0.5f, 1.0f));
        botNum->setRotation(180);
        botNum->setPosition(Vec2(size.width - 25, 15));
        _bg->addChild(botNum);
    }

    // 5. 右下角花色 (旋转)
    if (_topSuit) {
        auto botSuit = Sprite::create(suitPath);
        botSuit->setScale(0.5f);
        botSuit->setAnchorPoint(Vec2(0.5f, 1.0f));
        botSuit->setRotation(180);
        float botNumH = (_topNum) ? _topNum->getContentSize().height : 30;
        botSuit->setPosition(Vec2(size.width - 25, 15 + botNumH + 5));
        _bg->addChild(botSuit);
    }

    // 6. 中间大花色
    if (_model->getRank() <= 10) {
        _mainSuit = Sprite::create(suitPath);
        if (_mainSuit) {
            _mainSuit->setPosition(size.width / 2, size.height / 2);
            _bg->addChild(_mainSuit);
        }
    }

    // 7. 牌背
    // 如果没有 card_back.png，就复用 card_general.png 并染成蓝色
    _back = Sprite::create("card_general.png");
    if (!_back) {
        _back = Sprite::create();
        _back->setTextureRect(Rect(0, 0, size.width, size.height));
    }
    _back->setColor(Color3B(100, 150, 255)); // 蓝色背面
    // 【关键】背面也要居中
    _back->setPosition(size.width / 2, size.height / 2);
    this->addChild(_back);

    updateView();

    return true;
}

void CardView::updateView() {
    if (_model->isFaceUp()) {
        if (_bg) _bg->setVisible(true);
        if (_back) _back->setVisible(false);
    }
    else {
        if (_bg) _bg->setVisible(false);
        if (_back) _back->setVisible(true);
    }
}