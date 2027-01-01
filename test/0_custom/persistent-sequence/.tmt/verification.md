# persistent-sequence 驗證紀錄

**已完成**　2027-01-02 在 macOS 使用 GCC 16.2、GNU Make 和 tmt-cli 驗證。題包採 ICPC batch 規格。見[題面](statement/statement.md)、[出題備註](statement/author-notes.md)和 [Treap 測試](../persistent-sequence.test.cpp)。

## 結果

- `tmt gen` 的 $20$ 筆資料均通過生成、驗證、產生答案和檢查。兩組範例的輸入與答案都和 `generator/manual/` 逐位元組一致。移至最終目錄後用 `gen --verify-hash` 重新生成，所有雜湊值一致。
- `tmt invoke solutions/sol.cpp` 取得 $20/20$ AC，最慢一筆 $0.174$ 秒。`tmt verify` 在最終目錄回報 `0 warning, 0 error`。七份錯解都至少被一筆非範例測資判為 WA。
- 透過專案的自訂測資流程和 `oj-verify run --tle 3` 執行 Treap 測試，結果為 $20/20$ AC。以 `oj-bundle` 展開後再用 GNU C++23、ASan 及 UBSan 跑全部正式資料和 $100$ 組額外隨機對拍，皆通過。
- 未壓縮輸入與答案共 3,906,359 bytes，低於 $12$ MiB 預算。每筆 $3$ 秒、$1024$ MiB。單份解答時限合計 $60$ 秒，完整八份解答合計 $480$ 秒。最終驗證共 $160$ 次執行，逐筆紀錄的解答時間合計約 $3.923$ 秒，未計入編譯及檢查器開銷。

## 正確性核對

版本樹回溯時以分塊序列做逆操作。小例逐版複製陣列並直接計算每個下標的貢獻。參考解與 Treap 測試分開編譯，產生答案時不依賴被測模板。

獨立參考解以 GNU C++20 和 UBSan 重跑所有正式資料，並與暴力解核對其中 $15$ 筆較小資料的 $6619$ 筆操作及額外 $100$ 組隨機小例。隨機種子為 `880301`，Treap 測試另用 `20270102`。上述隨機小例僅用於本機交叉驗證。

另以一筆合法邊界輸入和 $11$ 筆不合法輸入檢查 validator。Checker 接受正確輸出，並拒絕缺項、多項、被竄改的值、小數與漏答。只有編輯的資料也檢查了空白輸出與多餘輸出的差別。

## 反例

範例一中整段反轉保留總和，卻將加權和由 $9$ 變成 $15$。範例二先把兩個元素分別改成 $9$ 和 $7$，再從相同版本分支，能檢查更新後舊版本的總和是否仍為 $16$。

下表的四個數字分別是 `samples`、`boundaries`、`versions`、`stress` 中的 WA 筆數。各組依序有 $2,7,7,4$ 筆。反例以測資名稱和從 $1$ 開始的輸出項目編號標示。列出的反例均已重跑 validator 並由正式 checker 判定。

| 解答 | 檢查的假設 | 預期 | 實測 | 各組 WA 筆數 | 反例 |
|---|---|---|---|---|---|
| [sol.cpp](solutions/sol.cpp) | 獨立參考解 | AC | AC | 0 / 0 / 0 / 0 | 全部通過 |
| [alias-siblings.cpp](solutions/alias-siblings.cpp) | 回溯時漏還原 REFLECT，影響兄弟版本 | WA | WA（10 筆） | 2 / 3 / 4 / 1 | `1-samples-2` 第 3 項，應為 `16`，得到 `-8` |
| [reverse-sum.cpp](solutions/reverse-sum.cpp) | 區塊反轉後沿用原方向的加權和 | WA | WA（10 筆） | 1 / 1 / 5 / 3 | `1-samples-1` 第 4 項，應為 `15`，得到 `9` |
| [wrong-compose.cpp](solutions/wrong-compose.cpp) | 把新標記合成在舊標記之前 | WA | WA（13 筆） | 1 / 2 / 6 / 4 | `1-samples-2` 第 3 項，應為 `16`，得到 `-8` |
| [no-shift.cpp](solutions/no-shift.cpp) | 相接區塊的權重未平移 | WA | WA（16 筆） | 1 / 4 / 7 / 4 | `1-samples-1` 第 8 項，應為 `9`，得到 `7` |
| [global-index.cpp](solutions/global-index.cpp) | 區間權重沿用全域位置 | WA | WA（13 筆） | 1 / 3 / 6 / 3 | `1-samples-1` 第 6 項，應為 `3`，得到 `4` |
| [stale-values.cpp](solutions/stale-values.cpp) | 更新整段摘要後，切開時仍用舊元素 | WA | WA（17 筆） | 2 / 4 / 7 / 4 | `1-samples-2` 第 3 項，應為 `16`，得到 `4` |
| [int-moment.cpp](solutions/int-moment.cpp) | 加權和僅保留 32 位元 | WA | WA（7 筆） | 0 / 0 / 3 / 4 | `3-versions-5` 第 2 項，應為 `16020000000`，得到 `-1159869184` |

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
