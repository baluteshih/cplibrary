# prefix-folds 驗證紀錄

**已完成**　2027-01-02 在 macOS 使用 GCC 16.2、GNU Make 和 tmt-cli 驗證。題包採 ICPC batch 規格。見[題面](statement/statement.md)、[出題備註](statement/author-notes.md)和 [Treap 測試](../prefix-folds.test.cpp)。

## 結果

- `tmt gen` 的 $20$ 筆資料均通過生成、驗證、產生答案和檢查。兩組範例的輸入與答案都和 `generator/manual/` 逐位元組一致。移至最終目錄後用 `gen --verify-hash` 重新生成，所有雜湊值一致。
- `tmt invoke solutions/sol.cpp` 取得 $20/20$ AC，最慢一筆 $0.465$ 秒。`tmt verify` 在最終目錄回報 `0 warning, 0 error`。七份錯解都至少被一筆非範例測資判為 WA。
- 透過專案的自訂測資流程和 `oj-verify run --tle 3` 執行 Treap 測試，結果為 $20/20$ AC。以 `oj-bundle` 展開後再用 GNU C++23、ASan 及 UBSan 跑全部正式資料和 $100$ 組額外隨機對拍，皆通過。
- 未壓縮輸入與答案共 9,604,280 bytes，低於 $20$ MiB 預算。每筆 $3$ 秒、$512$ MiB。單份解答時限合計 $60$ 秒，完整八份解答合計 $480$ 秒。最終驗證共 $160$ 次執行，逐筆紀錄的解答時間合計約 $8.468$ 秒，未計入編譯及檢查器開銷。

## 正確性核對

參考解以分塊和定期重建處理搬移。小例直接重組陣列切片，逐對比較相鄰元素。參考解與 Treap 測試分開編譯，產生答案時不依賴被測模板。

獨立參考解以 GNU C++20 和 UBSan 重跑所有正式資料，並與暴力解核對其中 $15$ 筆較小資料的 $6052$ 筆操作及額外 $100$ 組隨機小例。隨機種子為 `880301`，Treap 測試另用 `20270102`。上述隨機小例僅用於本機交叉驗證。

另以一筆合法邊界輸入和 $10$ 筆不合法輸入檢查 validator。Checker 接受正確輸出，並拒絕缺項、多項、被竄改的值、小數與漏答。

## 反例

在 `2-boundaries-2`，長度 $9$ 的遞增序列整段反轉後，從頭開始的嚴格遞增前綴長度應為 $1$。沿用反轉前的區塊資訊會誤答 $3$。

下表的四個數字分別是 `samples`、`boundaries`、`sequences`、`stress` 中的 WA 筆數。各組依序有 $2,7,7,4$ 筆。反例以測資名稱和從 $1$ 開始的輸出項目編號標示。列出的反例均已重跑 validator 並由正式 checker 判定。

| 解答 | 檢查的假設 | 預期 | 實測 | 各組 WA 筆數 | 反例 |
|---|---|---|---|---|---|
| [sol.cpp](solutions/sol.cpp) | 獨立參考解 | AC | AC | 0 / 0 / 0 / 0 | 全部通過 |
| [strict-cut.cpp](solutions/strict-cut.cpp) | 最大值等於門檻就停止 | WA | WA（17 筆） | 2 / 7 / 6 / 2 | `1-samples-2` 第 1 項，應為 `1`，得到 `0` |
| [filter.cpp](solutions/filter.cpp) | 超標後仍挑出較小元素 | WA | WA（16 筆） | 1 / 5 / 7 / 3 | `1-samples-1` 第 11 項，應為 `0`，得到 `2` |
| [move-only.cpp](solutions/move-only.cpp) | 只搬移不反轉 | WA | WA（18 筆） | 2 / 5 / 7 / 4 | `1-samples-2` 第 10 項，應為 `2`，得到 `1` |
| [reverse-only.cpp](solutions/reverse-only.cpp) | 只反轉不搬移 | WA | WA（17 筆） | 2 / 5 / 7 / 3 | `1-samples-2` 第 2 項，應為 `2`，得到 `1` |
| [stale-direction.cpp](solutions/stale-direction.cpp) | 反轉後沿用原方向的遞增摘要 | WA | WA（13 筆） | 0 / 3 / 7 / 3 | `2-boundaries-2` 第 4 項，應為 `1`，得到 `3` |
| [non-strict.cpp](solutions/non-strict.cpp) | 遞增前綴允許相等 | WA | WA（10 筆） | 1 / 3 / 4 / 2 | `1-samples-1` 第 1 項，應為 `2`，得到 `4` |
| [no-join-check.cpp](solutions/no-join-check.cpp) | 跳過跨區塊的相鄰比較 | WA | WA（18 筆） | 2 / 6 / 7 / 3 | `1-samples-2` 第 2 項，應為 `2`，得到 `5` |

## 重現

在本題的 `.tmt/` 目錄執行下列指令。測試環境的全域 `CXXFLAGS` 會覆寫題包編譯選項，並定義與 GCC 16 衝突的 `at_quick_exit` 巨集。因此僅在子 shell 中清除該變數。

```sh
(
    set -e
    unset CXXFLAGS
    export MAKE=gmake CXX=/opt/homebrew/bin/g++-16 LC_ALL=C
    python3 /Users/baluteshih/Project/tmt-cli/tmt.py gen --verify-hash -r
    python3 /Users/baluteshih/Project/tmt-cli/tmt.py invoke solutions/sol.cpp -r
    python3 /Users/baluteshih/Project/tmt-cli/tmt.py verify
)
```

題包使用的 `testlib.h` 在此 GCC 版本有 `-Wshadow` 與 `-Wmaybe-uninitialized` 編譯警告。`oj-verify` 調高本機堆疊上限及 `oj` 寫入版本查詢快取時受到環境限制，所有測資仍執行完畢。驗證範圍限於本題，未提交至外部評測站。
