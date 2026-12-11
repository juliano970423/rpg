#pragma once

#include <string>

namespace rpg {

// CI 的靈魂：不開介面也能證明「遊戲玩得完、戰鬥沒壞、存檔可讀」。
int runSelfTest(const std::string& dataDir);

// 只做節點圖靜態檢查與結局可達性。
int runValidate(const std::string& dataDir);

} // namespace rpg
