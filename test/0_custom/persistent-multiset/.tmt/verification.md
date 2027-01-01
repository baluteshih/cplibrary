# persistent-multiset 驗證紀錄

**已完成**　2027-01-02 在 macOS 使用 GCC 16.2、GNU Make 和 tmt-cli 驗證。題包採 ICPC batch 規格。見[題面](statement/statement.md)、[出題備註](statement/author-notes.md)和 [Treap 測試](../persistent-multiset.test.cpp)。

## 結果

- `tmt gen` 的 $20$ 筆資料均通過生成、驗證、產生答案和檢查。兩組範例的輸入與答案都和 `generator/manual/` 逐位元組一致。移至最終目錄後用 `gen --verify-hash` 重新生成，所有雜湊值一致。
- `tmt invoke solutions/sol.cpp` 取得 $20/20$ AC，最慢一筆 $0.041$ 秒。`tmt verify` 在最終目錄回報 `0 warning, 0 error`。七份錯解都至少被一筆非範例測資判為 WA。
- 透過專案的自訂測資流程和 `oj-verify run --tle 3` 執行 Treap 測試，結果為 $20/20$ AC。以 `oj-bundle` 展開後再用 GNU C++23、ASan 及 UBSan 跑全部正式資料和 $100$ 組額外隨機對拍，皆通過。
- 未壓縮輸入與答案共 6,277,427 bytes，低於 $16$ MiB 預算。每筆 $3$ 秒、$512$ MiB。單份解答時限合計 $60$ 秒，完整八份解答合計 $480$ 秒。最終驗證共 $160$ 次執行，逐筆紀錄的解答時間合計約 $2.162$ 秒，未計入編譯及檢查器開銷。

## 正確性核對

版本樹以顯式堆疊回溯，並以離散化後的 Fenwick tree 記錄頻率。小例逐版複製排序陣列，直接統計排名、出現次數及嚴格鄰居。參考解與 Treap 測試分開編譯，產生答案時不依賴被測模板。

獨立參考解以 GNU C++20 和 UBSan 重跑所有正式資料，並與暴力解核對其中 $14$ 筆較小資料的 $4518$ 筆操作及額外 $100$ 組隨機小例。隨機種子為 `880301`，Treap 測試另用 `20270102`。上述隨機小例僅用於本機交叉驗證。

另以一筆合法邊界輸入和 $9$ 筆不合法輸入檢查 validator。Checker 接受正確輸出，並拒絕缺項、多項、被竄改的值、小數與漏答。缺值標記須為大寫 `NONE`。只有編輯的資料也檢查了空白輸出與多餘輸出的差別。

## 反例

相同值連續插入三次再刪除一次，出現次數必須由 $3$ 變成 $2$。另有資料從無效刪除回到空集合的兄弟分支，能偵測錯誤的回滾。

下表的四個數字分別是 `samples`、`boundaries`、`versions`、`stress` 中的 WA 筆數。各組依序有 $2,7,7,4$ 筆。反例以測資名稱和從 $1$ 開始的輸出項目編號標示。列出的反例均已重跑 validator 並由正式 checker 判定。

| 解答 | 檢查的假設 | 預期 | 實測 | 各組 WA 筆數 | 反例 |
|---|---|---|---|---|---|
| [sol.cpp](solutions/sol.cpp) | 獨立參考解 | AC | AC | 0 / 0 / 0 / 0 | 全部通過 |
| [linear-history.cpp](solutions/linear-history.cpp) | 只延續最新版本，分叉時讀錯集合 | WA | WA（11 筆） | 2 / 2 / 6 / 1 | `1-samples-2` 第 10 項，應為 `NONE`，得到 `-2147483648` |
| [unique-keys.cpp](solutions/unique-keys.cpp) | 重複鍵只記一次 | WA | WA（13 筆） | 1 / 4 / 6 / 2 | `2-boundaries-3` 第 2 項，應為 `3`，得到 `1` |
| [erase-all.cpp](solutions/erase-all.cpp) | 刪除所有同值元素 | WA | WA（10 筆） | 1 / 3 / 5 / 1 | `2-boundaries-3` 第 6 項，應為 `2`，得到 `0` |
| [undo-missing.cpp](solutions/undo-missing.cpp) | 撤銷無效刪除時多插入一份 | WA | WA（7 筆） | 1 / 2 / 4 / 0 | `2-boundaries-2` 第 2 項，應為 `0`，得到 `1` |
| [inclusive-neighbors.cpp](solutions/inclusive-neighbors.cpp) | 把相等元素當嚴格前驅和後繼 | WA | WA（15 筆） | 2 / 4 / 6 / 3 | `2-boundaries-3` 第 3 項，應為 `NONE`，得到 `1` |
| [one-based.cpp](solutions/one-based.cpp) | 排名從一開始 | WA | WA（14 筆） | 2 / 2 / 6 / 4 | `1-samples-2` 第 9 項，應為 `-2147483648`，得到 `NONE` |
| [dfs-output.cpp](solutions/dfs-output.cpp) | 按深度優先順序輸出 | WA | WA（9 筆） | 1 / 3 / 5 / 0 | `2-boundaries-3` 第 9 項，應為 `1`，得到 `0` |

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
