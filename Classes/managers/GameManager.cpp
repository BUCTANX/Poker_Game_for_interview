#include "GameManager.h"
#include <cmath> // for abs

GameManager* GameManager::_instance = nullptr;

GameManager* GameManager::getInstance() {
    if (!_instance) {
        _instance = new GameManager();
    }
    return _instance;
}

bool GameManager::canEliminate(int rank1, int rank2) {
    // 基础规则：绝对值差为 1
    int diff = std::abs(rank1 - rank2);
    if (diff == 1) return true;

    // 扩展规则：通常 A(1) 和 K(13) 可以相连 (如果你需要这个规则，就把下面注释打开)
    // if ((rank1 == 1 && rank2 == 13) || (rank1 == 13 && rank2 == 1)) return true;

    return false;
}