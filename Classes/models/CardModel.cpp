#include "CardModel.h" 

USING_NS_CC;

CardModel* CardModel::create(CardSuit suit, int rank) {
    CardModel* model = new (std::nothrow) CardModel();
    if (model && model->init(suit, rank)) {
        model->autorelease();
        return model;
    }
    CC_SAFE_DELETE(model);
    return nullptr;
}

bool CardModel::init(CardSuit suit, int rank) {
    _suit = suit;
    _rank = rank;
    _isFaceUp = false; // 默认背面朝上
    return true;
}

std::string CardModel::getRankString() const {
    if (_rank == 1) return "A";
    if (_rank == 11) return "J";
    if (_rank == 12) return "Q";
    if (_rank == 13) return "K";
    return std::to_string(_rank);
}

std::string CardModel::getColorString() const {
    // 红桃和方块是红色
    if (_suit == CardSuit::HEART || _suit == CardSuit::DIAMOND) {
        return "red";
    }
    return "black";
}

std::string CardModel::getNumberImageName(bool isBig) const {
    // 目标格式范例: big_black_3.png 或 small_red_K.png
    // 文件夹前缀不要在这里加，交给 View 层去处理路径

    std::string sizeStr = isBig ? "big" : "small";
    std::string colorStr = getColorString();
    std::string rankStr = getRankString();

    // 拼接文件名
    return StringUtils::format("%s_%s_%s.png", sizeStr.c_str(), colorStr.c_str(), rankStr.c_str());
}

std::string CardModel::getSuitImageName() const {
    // 目标格式: spade.png, heart.png ...
    // 根据你的资源文件夹里的实际名字修改
    switch (_suit) {
    case CardSuit::SPADE:   return "spade.png";
    case CardSuit::HEART:   return "heart.png";
    case CardSuit::CLUB:    return "club.png";
    case CardSuit::DIAMOND: return "diamond.png";
    default: return "";
    }
}