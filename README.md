# 餘燼之劍 / Ember Sword

文字冒險 RPG（終端機介面）。玩家扮演被封印在聖劍裡的精靈，只能「建議」勇者，無法直接控制他。

## 建置

本機（Windows + MinGW g++，不需要 cmake）：

```bat
build.bat
```

會編到 `build\rpg.exe`，並自動跑一次 `--selftest`。

用 CMake（CI 用的同一條路）：

```bat
cmake -S . -B build-cmake -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake
```

> 請在**專案根目錄**執行，`data/` 是相對路徑。

## 執行

```bat
build\rpg.exe            :: 正常遊玩
build\rpg.exe --fast     :: 關掉打字機效果（錄影/除錯用）
build\rpg.exe --bot      :: 自動通關到真結局（不需要輸入，CI 與 demo 用）
build\rpg.exe --selftest :: 不開介面的自我測試（CI 用）
build\rpg.exe --validate :: 只檢查劇本節點圖與結局可達性
```

`--selftest` 會檢查：

1. 每個節點都有出口、每個選項的目標都存在
2. 結局 A / B / C 都真的走得到（BFS，不是人工確認）
3. 戰鬥三條不變量：魔王 4–8 回合死亡、聖劍技不能一擊殺、勇者至少撐 6 回合
4. 存檔 round-trip
5. 行動紀錄能壓成魔王出招權重、嘶吼台詞能取回

## 目錄

```
data/            劇本與數值（改這裡不用改 C++）
  act1..4.txt    一幕一個檔
  balance.txt    戰鬥數值（全部是比例）
  items.txt      物品表
  art/           終端機美術（40 欄文字檔）
save/            執行時產生（已 gitignore）
src/core/        Character / Player / Hero / Enemy / Boss / Item
src/story/       Scene / Condition / Effect / ScriptLoader / StoryEngine / Validator
src/battle/      ActionLog / Battle
src/save/        SaveManager
src/ui/          Console / Text / Canvas / Renderer / Screens
src/game/        Game / GameState / Balance / ItemLibrary / SelfTest
```

## 寫劇本

一行一個指令，`#` 開頭是註解。

```
@act 1
@scene a1_vow
@title 遴選
@art data/art/altar.txt
@speaker 勇者
@line 少年跪在祭壇前，雙手接過你。
@choice 順應使命 | 告訴他：你是被選中的人 | -> a1_road
@choice 有趣建議 | 問他怕不怕黑 | trust+1; set:knows_fear | -> a1_road
@choice [trust>=3 && flag:tea] 違背常識 | 質疑封印 | trust-1 | -> a1_road
```

- 選項格式：`@choice [條件] 類型 | 文字 | 效果 | -> 目標`
- 類型：`順應使命` / `有趣建議` / `違背常識` / `儀式`
- 條件：只用 `&&` 串接。可用變數 `trust`、`crack`、`loop`、`flag:名稱`、`item:編號`
- 效果：`trust+1`、`crack-2`、`set:旗標`、`clear:旗標`、`item:ash+2`
- 其他指令：`@battle 編號`、`@ending a|b|c`、`@goto 節點`、`@interlude 文字`

改完跑 `build\rpg.exe --validate`，它會告訴你哪一行壞掉。

## 改數值

全部在 `data/balance.txt`，用比例定義：

```
boss.hpMultiplier 3.5   # 魔王血量 = 勇者攻擊 × 3.5
boss.atkDivisor   6.0   # 魔王攻擊 = 魔王血量 / 6
```

所以換角色、換輪迴都不用回頭調數字。

## 存檔

- `save/meta.sav`：跨輪迴（魔王會用上一輪你的打法）
- `save/run.sav`：本輪進度（每個節點自動存）

格式是純文字，壞掉可以直接看。
