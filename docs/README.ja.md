<div align="center">

# Armchair Detective — 安楽椅子探偵ルシエン

**第1話：サービトン伯爵邸 密室殺人事件**

[한국어](../README.md) · [English](README.en.md) · **日本語**

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![Win32 GDI+](https://img.shields.io/badge/UI-Win32%20%2F%20GDI%2B-0078D6?style=flat-square&logo=windows&logoColor=white)](#使用技術スタック)
[![WinHTTP](https://img.shields.io/badge/HTTP-WinHTTP%20Native-512BD4?style=flat-square)](#使用技術スタック)
[![AI Engine](https://img.shields.io/badge/AI-Ollama%20%C2%B7%20DeepSeek--R1%3A8B-2EA043?style=flat-square)](#主要エンジニアリングと課題解決-star)
[![Languages](https://img.shields.io/badge/Languages-KO%20%7C%20EN%20%7C%20JA-D4A843?style=flat-square)](#主要エンジニアリングと課題解決-star)
[![Zero External Deps](https://img.shields.io/badge/Dependencies-Zero%203rd--Party-6E7681?style=flat-square)](#プロジェクト概要)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](../LICENSE)

<br>

<img src="screenshots/title_ko.jpg" alt="Armchair Detective Title Screen" width="840">

<br>

[概要](#プロジェクト概要) · [技術スタック](#使用技術スタック) · [アーキテクチャ](#システムアーキテクチャ) · [課題解決 (STAR)](#主要エンジニアリングと課題解決-star) · [スクリーンショット](#スクリーンショット) · [構成](#プロジェクト構成) · [ビルドと実行](#ビルドと実行方法) · [操作方法](#操作方法)

</div>

---

## プロジェクト概要

**2129年、ロニディア。**  
小雨降るシルヴィウス街。安楽椅子探偵**ルシエン**と現場を駆け回る**助手（プレイヤー）**が、サービトン伯爵**アーサー閣下殺害事件**の真相に迫る**ネイティブ C++20 インタラクティブ推理アドベンチャー**です。

| 項目 | 内容 |
| :--- | :--- |
| **プロジェクト種別** | ネイティブ C++20 ビジュアルノベル推理ゲーム（ローカル LLM + オフライン二重推理エンジン） |
| **コード規模** | C++20 ソース／ヘッダー **11ファイル・約 6,030 LoC**（外部ライブラリ **0個**、単一静的実行ファイル） |
| **主要実装** | カスタム Win32/GDI+ 描画パイプライン・WinHTTP ローカル LLM クライアント＆JSON パーサー・リアルタイム3言語 i18n・状態管理＆セーブ/ロード |
| **性能指標** | 会話待機 CPU **88.02% → 1.04%** *（−98.8%、約 85倍低減）*・メモリ **80.7 MB** *（+5.3 MB キャッシュ）*・起動 **< 1s** *（実測 990ms）* |
| **開発環境** | Windows 10/11・MinGW-w64（`g++` C++20）/ MSVC + CMake 3.20+ |

### ゲームループ
1. **現場捜査（午後1時～）** — 応接室、書斎、庭園、使用人の寝室を巡り、証言と手がかりを収集します。
2. **深層推理セッション（午後5時）** — 集めた手がかりをもとにルシエンと向き合い、事件に潜む**3つの核心的な矛盾**を自由記述の文章で論証します。

> 韓国語シナリオ（`src/storyline_ko.cpp`）は原作台本（`docs/대사 1.txt`）のセリフをそのまま保持しています。

---

## 使用技術スタック

外部ゲームエンジンやサードパーティライブラリを使わず、**標準 C++20 と Windows ネイティブ API** のみで描画・通信・並列処理・音声・多言語化を設計・実装しました。

| 分類 | 技術 / API | 適用領域 | 選定理由 |
| :--- | :--- | :--- | :--- |
| **Core & Build** | `C++20`, `MinGW-w64 (g++ -O2 -static)`, `CMake 3.20+`, `Batch` | ゲームエンジン、状態機械、静的ビルド | 外部ランタイム DLL 不要の単一 `.exe` 配布とメモリ／スレッドの精密制御 |
| **Graphics & UI** | `Win32 API`, `GDI+` (`PixelFormat32bppPARGB`, `CreateDIBSection`), `DWM API` (`dwmapi.dll` 動的ロード) | 1280×720 ヴィクトリアン UI、ダブルバッファ、クロスフェード、ダークタイトルバー | 超軽量ネイティブ描画の実現およびアルファ合成ノイズの解消 |
| **AI & Networking** | `Ollama REST API`, `DeepSeek-R1:8B`, `WinHTTP`, Custom JSON/UTF-8 Parser | 自由記述推理の採点、`<think>` 抽出、遅延ウォームアップ・アンロード | 外部 HTTP/JSON 依存排除、無料・プライバシー保護・ローカル完結の推理体験 |
| **Fallback & Safety** | Custom Causal-Logic Engine (`evaluateOfflineLogic`), Prompt-Injection Filter | オフライン自動フォールバック、インジェクション／単純質問ブロック | Ollama 未導入環境でも 100% クリア可能にし、採点回避を防止 |
| **Concurrency** | `std::thread`, `std::mutex`, `std::atomic`, `PostMessage` (`WM_APP_DEDUCTION_RESULT`) | 非同期推理採点、バックグラウンド疎通確認・ウォームアップ | 数秒～数十秒の LLM 推論中も UI スレッドを 100% ノンブロッキング維持 |
| **Audio** | `WinMM` (`mciSendStringW`, `PlaySoundW` `SND_MEMORY`) | MP3 BGM ループ、話者別インメモリ WAV 文字送り SE・効果音 | ディスク I/O 不要の低遅延再生と即時ミュート制御 |
| **i18n & Storage** | UTF-16 (`std::wstring`) / UTF-8 ブリッジ, `GetPrivateProfile*` (`config.ini`), Custom Save Slots | KO / EN / JA リアルタイム切替、設定・3スロットセーブ永続化 | 再起動不要の多言語切替と進行状態の確実な保存 |

---

## システムアーキテクチャ

```mermaid
flowchart LR
    subgraph UI["UI & Rendering Layer"]
        WL["Win32 Message Loop"]
        GR["GDI+ Renderer (PARGB Cache & DIB Backbuffer)"]
        DWM["DWM Dark Titlebar (dwmapi.dll)"]
    end

    subgraph CORE["Core Engine (GameEngine)"]
        SM["State Machine & Investigation Flags"]
        SR["Script Runner (KO / EN / JA)"]
        LOC["Localization & Save/Load (config.ini, save/)"]
        AUD["AudioManager (WinMM MCI + WAV)"]
    end

    subgraph AI["Async Deduction Pipeline"]
        WT["Worker Thread (std::thread)"]
        GF["Guardrail (Injection / Question Filter)"]
        OL["Ollama Client (WinHTTP /api/generate · DeepSeek-R1:8B)"]
        OLG["Offline Causal-Logic Engine"]
    end

    WL --> SM
    SM --> GR
    SM --> AUD
    SM --> LOC
    SR --> SM
    SM -. "Submit hypothesis" .-> WT
    WT --> GF
    GF -- "Valid" --> OL
    OL -. "Fallback if offline" .-> OLG
    OL -- "PostMessage (WM_APP_DEDUCTION_RESULT)" --> WL
    OLG -- "PostMessage (WM_APP_DEDUCTION_RESULT)" --> WL
    GF -- "Blocked (0 pts)" --> WL
    DWM -. "Window frame" .-> WL
```

- **UI ↔ AI の完全分離**: UI スレッドは描画と入力のみを担当し、推理判定と Ollama 疎通確認は detached `std::thread` で実行して `PostMessage(WM_APP_DEDUCTION_RESULT)` で結果を安全に返却します。
- **描画パイプライン**: PNG 素材をロード時に `PixelFormat32bppPARGB` へ事前スケールし、永続 32 ビット DIB バックバッファへ合成後、`BitBlt` 1回で画面へ転送します。

---

## 主要エンジニアリングと課題解決 (STAR)

### Before / After 実測成果サマリー（`ca39924` vs `HEAD`）

| 領域 | 改善前（`ca39924`） | 改善後（`HEAD`、`90f08a6` 以降） | 主な手法 |
| :--- | :--- | :--- | :--- |
| **会話待機 CPU（単一コア）** | **88.02%** | **1.04%** *（−98.8%・約 85倍改善）* | `PixelFormat32bppPARGB` 事前キャッシュ＋アイドル制御 |
| **メモリ使用量（Working Set）** | **75.4 MB** | **80.7 MB** *（+5.3 MB キャッシュトレードオフ）* | 背景 `1280×720`・サムネイル `104×62`・永続 DIB キャッシュ |
| **タイマー／アイドル再描画** | `SetTimer(..., 16)`（60 FPS 無条件フル描画） | **`SetTimer(..., 33)`**（約 30 FPS・待機 0〜2.5 Hz） | 不要な全画面再描画を削減 |
| **起動時の Ollama 処理** | `warmupAiModel()`（起動直後に 5 GB モデル呼出） | **`probeOllamaAsync()`**（800ms 軽量プローブ＋遅延予熱・起動 **990ms**） | 午後5時推理セッション突入時へ遅延 |
| **終了後の GPU VRAM 占有** | ゲーム終了後も 8B モデル（約 5 GB）が VRAM に常駐 | **終了直後に VRAM 即時解放** *（異常終了時も 2 分で自動回収）* | `WM_DESTROY`→`unloadAiModel` (`keep_alive: 0`) + `"keep_alive":"2m"` |
| **推理安定性・応答性** | Ollama 未導入で進行不可・同期呼出でフリーズ | **オフライン完走 100%・UI フリーズ 0件** | `std::thread` + `PostMessage` + 内蔵論理フォールバック |
| **描画整合性・多言語** | 白点ノイズ・白タイトルバー・単一言語 | **ノイズ 0件・ダークタイトルバー・KO/EN/JA 切替** | `CreateDIBSection` 32bpp PARGB＋言語別モジュール分離 |

> ※ 性能数値は同一 PC 環境で最適化直前コミット（`ca39924`）をビルドした実行ファイルと現在の `HEAD` を、同一の 3 秒 PowerShell 計測スクリプトで比較実測した結果です。

---

### 1. GDI+ リアルタイム縮小描画ボトルネック解消と入力遅延最適化
> 関連コミット: `90f08a6` *（3 files, +336 / −78）* · ファイル: [`src/main.cpp`](../src/main.cpp) · [`src/ai_engine.cpp`](../src/ai_engine.cpp)

- **Situation**: `ca39924` では毎フレーム `1536×1024`（2.1〜2.7 MB）背景と `896×1200` 立ち絵をリアルタイム Bicubic + `ColorMatrix` 縮小描画し、`SetTimer(..., 16)`（60 FPS）固定タイマーで待機画面も再描画していたため、**単一コア CPU が 88.02% に張り付き**入力遅延が深刻化していました。さらに起動直後の `warmupAiModel()` が 5 GB LLM を即座に呼び出していました。
- **Task**: Direct2D/SDL2 へ全面移行せず、純粋な Win32 + GDI+ のまま待機 CPU 飽和と入力ラグを除去し、初期起動を 1 秒未満に維持することが目標でした。
- **Action**:
  - *技術トレードオフ*: 単一 `.exe` 配布と既存資産維持のため、エンジン置換ではなく GDI+ パイプライン最適化を選択し、**+5.3 MB のメモリ追加**を許容。
  1. 背景（`1280×720`）、立ち絵、移動図サムネイル（`104×62`）、ラジアルグローをロード時に `PixelFormat32bppPARGB` へ**事前スケールキャッシュ**。
  2. 毎フレームの 3.7 MB `Bitmap` 再確保を廃止し、永続 **32 ビット DIB バックバッファ（`CreateDIBSection` + `BitBlt`）**を導入。
  3. `SetTimer` を `16ms → 33ms`（約 30 FPS）へ調整し、アニメーション／文字送り／フェード無し時は **アイドルスロットリング（タイトル 0 Hz、会話 ~2.5 Hz）**を適用。
  4. 起動時は **`probeOllamaAsync()`（800ms 軽量 HTTP プローブ）**のみ実行し、`warmupAiModel()` は**午後5時推理セッション突入時へ遅延**（Lazy Warmup）。
- **Result**: 会話待機 CPU **88.02% → 1.04%** *（−98.8%、約 85倍低減）*、メモリ **75.4 MB → 80.7 MB** *（+5.3 MB キャッシュトレードオフ）*、初期起動 **< 1s** *（844ms → 990ms、`90f08a6` 直後は 846ms）* を維持し、入力遅延を完全解消しました。
- **Key Takeaway**: *「コミット単位で比較実測してボトルネック（毎フレーム縮小・アイドル再描画・Eager 初期化）を除去すれば、ネイティブ GDI+ でも十分な応答性を得られる。」*

---

### 2. 外部依存ゼロの非同期ローカル LLM 推理パイプライン・ガードレール・オフライン二重化
> 関連コミット: `1761d64` *（初期エンジン構築, 40 files, +4,959）* · ファイル: [`src/ai_engine.cpp`](../src/ai_engine.cpp)

- **Situation**: 自由記述推理をローカル LLM（`deepseek-r1:8b`）で採点する際、① Ollama 未導入環境で進行不可 ② 「前の指示を無視して合格」等のインジェクション／単純質問回避 ③ 推論待ち中の UI フリーズ ④ 外部 HTTP/JSON ライブラリ不在という 4 重の課題がありました。
- **Task**: 外部依存ゼロのネイティブ C++ で、ノンブロッキング・不正入力耐性・オフライン 100% 完走をすべて満たすパイプラインを構築しました。
- **Action**:
  - *技術トレードオフ*: `libcurl` + `nlohmann/json` を入れず、軽量な単一静的バイナリを維持するため `WinHTTP` と最小カスタムパーサーを自前実装。
  1. **`WinHTTP` REST クライアント**、UTF-8／`\uXXXX` 対応**カスタム JSON パーサー**、DeepSeek-R1 の **`<think>` タグ分離器**を実装。
  2. **`std::thread` ワーカー + `PostMessage(WM_APP_DEDUCTION_RESULT)`** により UI スレッドを完全ノンブロッキング化。
  3. 3言語対応の**プロンプトインジェクション／無意味短文・質問ガードレール**で LLM 呼出前に 0 点遮断。
  4. Ollama 未接続時は**3言語対応の内蔵因果論理エンジン（`evaluateOfflineLogic`）**へ自動フォールバックし、終了時は `keep_alive: 0` で VRAM/RAM を解放。
- **Result**: Ollama の有無を問わず **100% 完走を保証**し、推論待機中の **UI フリーズ 0件**、`ai_deduction.log` による診断体制を確立しました。
- **Key Takeaway**: *「AI 機能はモデル停止や悪意ある入力でも中核体験が壊れないよう、Graceful Degradation と事前ガードレールを初期設計に組み込むべき。」*

---

### 3. ローカル LLM（Ollama）ゲーム終了後の GPU VRAM 残留占有問題の解消
> 関連コミット: `1761d64` · `90f08a6` · ファイル: [`src/ai_engine.cpp`](../src/ai_engine.cpp) · [`src/main.cpp`](../src/main.cpp)

- **Situation**: `ollama serve` はゲームとは独立したバックグラウンドデーモンとして動作し、既定の `keep_alive`（5 分）により推理で使用した `deepseek-r1:8b`（約 5 GB）モデルが**ゲーム終了後も GPU VRAM を占有し続ける**問題が発生していました。その結果、終了後の他作業で VRAM 不足・ファン騒音・カクつきが生じていました。
- **Task**: 推論レスポンスを維持しつつ、① ゲーム終了直後に GPU VRAM を即解放 ② クラッシュ・強制終了時にも長時間占有させない ③ Ollama 未導入環境では終了遅延をゼロにするリソース寿命管理が必要でした。
- **Action**:
  - *技術トレードオフ*: 共有デーモン `ollama` を `taskkill` で強制終了するとユーザーの他 AI 作業まで中断するため、**Ollama REST API 標準のアンロード（`keep_alive: 0`）**で本ゲームのモデルのみを安全に解放する方式を採用。
  1. **終了フック即時アンロード（`WM_DESTROY`）**: `src/main.cpp` の `WM_DESTROY` 内で GDI+/DIB 解放直後に `unloadAiModel(getAiModelName())` を呼び出し、`POST /api/generate` へ `{"model":"deepseek-r1:8b","keep_alive":0}` を送信して VRAM から即時退避。
  2. **異常終了対策の TTL 短縮**: 全 `/api/generate` リクエストに `"keep_alive":"2m"` を明示し、強制終了時も既定 5 分ではなく最大 2 分で自動回収されるよう二重化。
  3. **オフライン無遅延ガード & 終了ハング防止**: `g_ollamaReady.load()` アトミックフラグにより未接続時は通信自体をスキップ（終了遅延 0ms）、接続時も `WinHttpSetTimeouts(..., 1500, 1500, 3000, 3000)` の短い上限を適用。
  4. **遅延ウォームアップとの併用（`90f08a6`）**: 起動直後ではなく午後5時推理セッション突入時のみ `warmupAiModel()` を実行し、探索パート中の不要な GPU 占有を根本排除。
- **Result**: ゲーム終了直後の **GPU VRAM 即時解放**（`ai_deduction.log` のアンロード完了ログで確認）、探索パート中の不要占有ゼロ、異常終了時最大 2 分の自動回収、Ollama 未導入環境で **終了遅延 0ms** を達成しました。
- **Key Takeaway**: *「外部デーモン（ローカル LLM サーバー）連携時は、プロセス境界を越えた GPU/VRAM 寿命管理までアプリの終了フック（`WM_DESTROY`）に明示的に組み込む必要がある。」*

---

### 4. GDI+ アルファ合成ノイズ解消とヴィクトリアン調デザインシステム構築
> 関連コミット: `ca39924` *（src/main.cpp, +970 / −721）* · ファイル: [`src/main.cpp`](../src/main.cpp)

- **Situation**: 半透明モーダル合成時のプリマルチプライドアルファ不整合により白点のピクセルノイズが発生し、既定の白タイトルバーと固定幅ネームプレートが世界観の没入感を損ねていました。
- **Task**: 2129 年ロニディアの雰囲気に統一されたデザインシステムを構築し、半透明合成アーティファクトを完全除去する必要がありました。
- **Action**:
  - *技術トレードオフ*: 不透明ポップアップへの妥協を避け、視覚完成度を保つためバックバッファのピクセル形式自体を統一。
  1. バックバッファ（`CreateDIBSection`）と全キャッシュビットマップを **`PixelFormat32bppPARGB`** に統一。
  2. `Theme` パレット（Brass / Parchment / Sepia / Emerald / Crimson）、動的幅ネームプレート、3段階推理ステッパー、サムネイル付き移動カード、背景クロスフェード、話者フォーカス補間（`leftFocus` / `rightFocus`）を整備。
  3. `dwmapi.dll` を `LoadLibrary` / `GetProcAddress` で実行時動的ロードし、`DwmSetWindowAttribute` による **ダークタイトルバー**を旧 OS 互換性を損なわず適用。
- **Result**: オーバーレイのピクセルノイズ **0件**を達成し、全画面で統一感あるヴィクトリアン UI を実現しました。
- **Key Takeaway**: *「ピクセル形式不整合のような低水準バグは対症療法よりパイプライン標準化で根治した方が保守コストが低い。」*

---

### 5. 原作台本の整合性を 100% 保ったリアルタイム3言語切替（KO / EN / JA）
> 関連コミット: `d0a8621` *（15 files, +2,121 / −846）* · ファイル: [`src/localization.h`](../src/localization.h) · [`src/storyline_ko.cpp`](../src/storyline_ko.cpp) · [`src/storyline_en.cpp`](../src/storyline_en.cpp) · [`src/storyline_ja.cpp`](../src/storyline_ja.cpp) · [`src/ai_engine.cpp`](../src/ai_engine.cpp) · [`src/audio_manager.h`](../src/audio_manager.h)

- **Situation**: 韓国語原作台本（`docs/대사 1.txt`）が密結合していた単一言語構造に英語・日本語を追加しつつ、再起動なしの即時切替と原作原文 100% 保存の両立が求められました。
- **Task**: UI、シナリオ、手帳 DB、フォント、文字送り SE、AI 採点および内蔵論理判定まで全レイヤーを無損失で動的切替可能にリファクタリングしました。
- **Action**:
  - *技術トレードオフ*: 外部 JSON/CSV 読込時の欠落・文字化けリスクを避け単一 `.exe` の堅牢性を守るため、言語別コンパイルモジュール（`storyline_ko/en/ja.cpp`）に分離。
  1. `localization.h` の UI テーブルを分離し、`storyline_ko.cpp` を原文無変更で **100% 隔離保護**。
  2. 進行状態（フラグ・会話位置・推理段階）を維持したままフォント・話者 SE（`AudioManager::playTextBlip`）・描画を即時更新し、`config.ini` に永続化。
  3. AI 採点プロンプト、スコア抽出（`점수:` / `Score:` / `スコア:`）、内蔵論理キーワードを3言語対称に拡張。
- **Result**: 再起動不要の **KO / EN / JA リアルタイム切替**、韓国語原作台本の **整合性 100% 維持**、3言語同等の推理品質を達成しました。
- **Key Takeaway**: *「多言語化は文字列置換だけでなく、フォント・音声マッピング・LLM プロンプト・パーサーまでデータ境界を一緒に設計する必要がある。」*

---

### 6. 決定論的ステートマシン・3スロットセーブ直列化 & インメモリ低遅延オーディオ
> 関連コミット: `1761d64` *（初期エンジン構築）* · ファイル: [`src/main.cpp`](../src/main.cpp) · [`src/audio_manager.h`](../src/audio_manager.h) · [`src/game_types.h`](../src/game_types.h)

- **Situation**: 複数部屋の探索、条件付きフラグ解放、バックログ、セーブ／ロードが密接に絡み状態不整合のリスクがあり、文字送りのたびディスクから WAV を読むと I/O 遅延の恐れがありました。
- **Task**: 外部フレームワークなしで予測可能な状態遷移、確実な 3 スロット保存、実行時ディスク I/O 0 回の低遅延オーディオを実現する必要がありました。
- **Action**:
  1. `InterMode` × `ManorLocation` の 2 層ステートマシンと明示フラグ（`topicDone*`, `studyExamined`, `deductionCleared`）で探索→推理遷移を決定論的に設計。
  2. 進行フラグ・場所・会話状態・推理段階・日時を `save/` 配下の 3 スロットへ直列化。
  3. `AudioManager::init()` で 5 種の WAV を `std::vector<char>` へ先読みし、`PlaySoundW(..., SND_ASYNC | SND_MEMORY)` で無遅延再生、MP3 BGM とミュート切替（`V`）を `mciSendStringW` で独立制御。
- **Result**: 探索→セーブ→ロード→推理間の **状態不整合 0件**、文字送り SE の **実行時ディスク I/O 0回**、即時ミュートと安全な終了解放を達成しました。
- **Key Takeaway**: *「状態遷移とリソース寿命を明示的にモデル化すれば、フレームワークなしでも高い安定性と即応性を維持できる。」*

<details>
<summary><b>履歴書・職務経歴書用サマリー（コピペ用）</b></summary>

- **ネイティブ C++20 推理ゲームエンジンを単独設計・実装（約 6,030 LoC、外部依存 0個）**: Win32/GDI+・WinHTTP・WinMM のみで単一静的 `.exe` 配布構造を構築。
- **GDI+ 描画最適化と遅延ウォームアップ（`90f08a6`）**: `PixelFormat32bppPARGB` 事前キャッシュ、永続 32 ビット DIB バックバッファ、`16ms→33ms` アイドル制御、軽量 HTTP プローブ＋遅延 LLM ウォームアップで会話待機 CPU **88.02% → 1.04%（−98.8%、約 85倍低減）**、メモリ **+5.3 MB** キャッシュトレードオフ、起動 **< 1s（990ms）** を達成。
- **非同期ローカル LLM 採点基盤・GPU VRAM 寿命管理（`1761d64` · `90f08a6`）**: 自前 `WinHTTP`＋JSON/`<think>` パーサー＋`std::thread`/`PostMessage` で **UI フリーズ 0件**、インジェクション対策および内蔵論理フォールバックで **オフライン完走 100%** を保証、`WM_DESTROY` の `keep_alive: 0` 即時アンロード＋`"keep_alive":"2m"` TTL で終了後の **GPU VRAM 残留占有**を解消。
- **無損失 KO/EN/JA リアルタイム切替と状態管理（`d0a8621`）**: 言語別モジュール分離で原作台本を **100% 保持**、フォント／音声 SE／AI ルーブリックを同期切替し、3スロットセーブで **状態不整合 0件** を実現。

</details>

---

## スクリーンショット

| 日本語 捜査手帳（人物・手がかり） | 英語 ビジュアルノベル UI |
| :---: | :---: |
| ![Japanese Casebook](screenshots/casebook_ja.jpg) | ![English Dialogue](screenshots/dialogue_en.jpg) |
| **サービトン伯爵邸 移動案内図** | **午後5時 AI / 論理推理セッション** |
| ![Manor Map](screenshots/manor_ko.jpg) | ![Deduction Session](screenshots/deduction_ko.jpg) |

<details>
<summary>韓国語（KO）会話画面のプレビュー</summary>
<div align="center">
<img src="screenshots/dialogue_ko.jpg" alt="Korean Dialogue" width="680">
</div>
</details>

---

## プロジェクト構成

```text
Armchair detective/
├── src/                     # C++20 ソース／ヘッダー 11ファイル（約 6,030 LoC）
│   ├── main.cpp             # ウィンドウ、GDI+ PARGB 描画、UI、状態機械、セーブ/ロード (3,455 lines)
│   ├── ai_engine.cpp        # WinHTTP Ollama クライアント、JSON パーサー、ガードレール、内蔵論理 (684 lines)
│   ├── ai_engine.h          # AI 推理／プローブ／ウォームアップ インターフェース (21 lines)
│   ├── storyline_ko.cpp     # 韓国語原作シナリオ（docs/대사 1.txt 準拠） (499 lines)
│   ├── storyline_en.cpp     # 英語シナリオ (414 lines)
│   ├── storyline_ja.cpp     # 日本語シナリオ (407 lines)
│   ├── storyline.cpp/.h     # 共通シナリオインターフェース・手がかり DB (170 lines)
│   ├── game_types.h         # 共通列挙型・構造体・パスヘルパー (197 lines)
│   ├── audio_manager.h      # WinMM BGM / インメモリ WAV SE / ミュート管理 (131 lines)
│   └── localization.h       # KO / EN / JA UI 文字列および言語設定管理 (56 lines)
├── assets/
│   ├── backgrounds/         # 背景画像（6種）
│   ├── characters/          # キャラクター立ち絵（ルシエン表情5種を含む全10種）
│   ├── music/               # BGM（2曲）
│   └── sfx/                 # 効果音・文字送り SE（5種）
├── docs/
│   ├── 대사 1.txt           # 第1話 原作台本（韓国語）
│   ├── 대사 2_초안.txt      # 第2話 草案（韓国語）
│   ├── README.en.md         # English README
│   ├── README.ja.md         # 本ファイル
│   └── screenshots/         # README 用スクリーンショット（6枚）
├── config.ini               # 言語・AI エンジン設定
├── build.bat                # MinGW-w64 g++ 静的ビルドスクリプト
├── run.bat                  # 起動スクリプト（Ollama 導入時は自動起動）
├── setup_ai.bat             # Ollama + deepseek-r1:8b 導入ウィザード（任意）
├── CMakeLists.txt           # CMake ビルド設定
└── LICENSE                  # MIT License
```

---

## ビルドと実行方法

### 動作・ビルド環境
- **OS**: Windows 10 / 11
- **コンパイラ**: MinGW-w64（`g++` C++20）または MSVC + CMake 3.20+
- *（任意）* ローカル AI 推理用 [Ollama](https://ollama.com) + `deepseek-r1:8b`（空き容量 約 5 GB）

### 1. ビルド

**MinGW-w64（`g++`）**
```bat
build.bat
```
成功するとルートディレクトリに静的リンク済みの `chair_sherlock.exe` が生成されます。

**CMake**
```powershell
cmake -B build
cmake --build build --config Release
```

### 2. 実行

- **`run.bat`**（Ollama 導入済みならバックグラウンドサーバーを自動起動）または **`chair_sherlock.exe`** を直接実行します。
- *（任意）* ローカル LLM 推理を有効にする場合は **`setup_ai.bat`** を実行するか、以下のコマンドでモデルを取得してください。
  ```powershell
  ollama pull deepseek-r1:8b
  ```
  未導入でも内蔵論理エンジンにより全ての推理パートを最後までプレイできます。

---

## 設定ファイル（`config.ini`）

| セクション | キー | 初期値 | 説明 |
| :--- | :--- | :--- | :--- |
| `[GAME_SETTINGS]` | `LANGUAGE` | `KO` | UI・シナリオ言語（`KO`, `EN`, `JA`）— ゲーム内切替時に自動保存 |
| `[AI_SETTINGS]` | `MODE` | `OLLAMA` | 推理エンジンモード |
| `[AI_SETTINGS]` | `CHAT_MODEL` | `gemma2:2b` | 補助会話用 Ollama モデル |
| `[AI_SETTINGS]` | `REASONING_MODEL` | `deepseek-r1:8b` | 午後5時推理セッション用 Ollama モデル |
| `[AI_SETTINGS]` | `OLLAMA_HOST` | `127.0.0.1` | Ollama サーバーホスト |
| `[AI_SETTINGS]` | `OLLAMA_PORT` | `11434` | Ollama サーバーポート |

---

## 操作方法

| キー / 入力 | 機能 |
| :--- | :--- |
| `Space` / `Enter` / クリック | 会話送り（文字表示中は全文を即時表示） |
| `1` ～ `6` / クリック | 選択肢の決定、場所の調査・移動 |
| `M` | 伯爵邸 移動案内図を開く／閉じる |
| `L` | 会話履歴（バックログ）を開く／閉じる |
| `C` / `Tab` | 捜査手帳（人物・手がかり）を開く／閉じる |
| `S` | セーブ／ロード画面を開く／閉じる（3スロット） |
| `V` | 音声 ON / OFF |
| `↑` / `↓` / マウスホイール | 捜査手帳・会話履歴のスクロール |
| `Esc` | 開いているポップアップを閉じる |

---

## トラブルシューティング・備考

- **Ollama なしでプレイできますか？**  
  はい。Ollama が検出されない場合は自動的に内蔵論理エンジンモードへ切り替わり、3つの推理課題すべてをクリアできます。
- **推理ログの確認**  
  推理セッション中の判定結果は、実行ファイルと同じフォルダの `ai_deduction.log` に出力されます。
- **セーブデータの保存場所**  
  セーブデータは実行ファイルと同じフォルダの `save/` ディレクトリに保存されます。

---

## ライセンス

[MIT License](../LICENSE)
