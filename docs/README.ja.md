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
| **性能指標** | 初期起動 **846ms**・タイトル待機 CPU **0.78%**・会話待機 CPU **2.34%** |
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

### 1. GDI+ 描画ボトルネックと入力遅延の根本解消
> 関連ファイル: [`src/main.cpp`](../src/main.cpp) · [`src/ai_engine.cpp`](../src/ai_engine.cpp)

- **Situation**: 毎フレーム 2〜3 MB の高解像度 PNG をリアルタイムでバイキュービック縮小描画し、60 FPS（`16ms`）固定タイマーで待機中も再描画していたため、CPU 負荷と入力遅延が増大していました。さらに起動直後の 5 GB LLM ウォームアップが初期起動を重くしていました。
- **Task**: 外部ゲームエンジンを導入せず、純粋な Win32 + GDI+ のまま入力遅延を除去し、待機 CPU 使用率と起動時間を最小化することが目標でした。
- **Action**:
  1. 背景（1280×720）、立ち絵、移動図サムネイル（104×62）、ラジアルグローをロード時に `PixelFormat32bppPARGB` へ**事前スケールキャッシュ**。
  2. 毎フレームのバッファ確保を廃止し、永続 **32 ビット DIB バックバッファ（`CreateDIBSection` + `BitBlt`）**を導入。
  3. タイマーを `33ms`（約 30 FPS）に調整し、**アイドル時は 0〜2.5 Hz にスロットリング**。
  4. 起動時は **800ms の軽量 HTTP プローブ（`probeOllamaAsync`）**のみ実行し、LLM ウォームアップ（`warmupAiModel`）は**午後5時推理セッション突入時へ遅延**（Lazy Warmup）。
- **Result**: 初期起動 **846ms**、タイトル待機 CPU **0.78%**、会話待機 CPU **2.34%** まで最適化し、体感の入力ラグを完全に解消しました。

---

### 2. 非同期ローカル LLM 推理パイプライン・インジェクション対策・オフライン二重化
> 関連ファイル: [`src/ai_engine.cpp`](../src/ai_engine.cpp)

- **Situation**: 自由記述推理をローカル LLM（`deepseek-r1:8b`）で採点する際、① Ollama 未導入環境で進行不可 ② 「前の指示を無視して合格」等のプロンプトインジェクション／単純質問による回避 ③ 推論待ち中の UI フリーズ ④ 外部 HTTP/JSON ライブラリ不在という制約がありました。
- **Task**: 外部依存ゼロのネイティブ C++ で安全かつノンブロッキングな採点パイプラインを構築し、オフラインでも 100% 完走できる仕組みを実現する必要がありました。
- **Action**:
  1. **`WinHTTP` REST クライアント**、UTF-8／`\uXXXX` 対応の**カスタム JSON パーサー**、DeepSeek-R1 の **`<think>` タグ分離器**を自前実装。
  2. **`std::thread` ワーカー + `PostMessage(WM_APP_DEDUCTION_RESULT)`** により UI スレッドを完全ノンブロッキング化。
  3. 3言語対応の**プロンプトインジェクション／無意味短文・質問ガードレール**を LLM 呼び出し前に配置。
  4. Ollama 未接続時は**3言語対応の内蔵因果論理エンジン（`evaluateOfflineLogic`）**へ自動フォールバックし、終了時は `keep_alive: 0` でモデルをアンロード。
- **Result**: Ollama の有無を問わず **100% 完走を保証**し、推論待機中の **UI フリーズ 0件**、`ai_deduction.log` による診断体制を確立しました。

---

### 3. GDI+ アルファ合成ノイズ解消とヴィクトリアン調デザインシステム構築
> 関連ファイル: [`src/main.cpp`](../src/main.cpp)

- **Situation**: 半透明モーダル合成時のプリマルチプライドアルファ不整合により白点のピクセルノイズが発生し、既定の白タイトルバーと固定幅ネームプレートが世界観の没入感を損ねていました。
- **Task**: 2129 年ロニディアの雰囲気に統一されたデザインシステムを構築し、描画アーティファクトを完全に除去する必要がありました。
- **Action**:
  1. `Theme` パレット（Brass / Parchment / Sepia / Emerald / Crimson）、動的幅ネームプレート、3段階推理ステッパー、サムネイル付き移動カード、背景クロスフェード、話者フォーカス補間（`leftFocus` / `rightFocus`）を整備。
  2. バックバッファおよび全キャッシュビットマップを **`CreateDIBSection` + `PixelFormat32bppPARGB`** に統一。
  3. `dwmapi.dll` を実行時動的ロードし、`DwmSetWindowAttribute` による **ダークタイトルバー**を旧 OS 互換性を損なわず適用。
- **Result**: オーバーレイのピクセルノイズ **0件**を達成し、全画面で統一感あるヴィクトリアン UI を実現しました。

---

### 4. 原作台本の整合性を保ったリアルタイム3言語切替（KO / EN / JA）
> 関連ファイル: [`src/localization.h`](../src/localization.h) · [`src/storyline_ko.cpp`](../src/storyline_ko.cpp) · [`src/storyline_en.cpp`](../src/storyline_en.cpp) · [`src/storyline_ja.cpp`](../src/storyline_ja.cpp) · [`src/ai_engine.cpp`](../src/ai_engine.cpp) · [`src/audio_manager.h`](../src/audio_manager.h)

- **Situation**: 韓国語原作台本（`docs/대사 1.txt`）が密結合していた単一言語構造に英語・日本語を追加しつつ、再起動なしの即時切替と原作原文 100% 保存の両立が求められました。
- **Task**: UI、シナリオ、手帳 DB、フォント、文字送り SE、AI 採点および内蔵論理判定まで全レイヤーを無損失で動的切替可能にリファクタリングしました。
- **Action**:
  1. `localization.h` の UI テーブルと言語別シナリオ（`storyline_ko/en/ja.cpp`）へ分離し、`storyline_ko.cpp` を原文無変更で隔離保護。
  2. 進行状態（フラグ・会話位置・推理段階）を維持したままフォント・話者 SE（`AudioManager::playTextBlip`）・描画を即時更新し、`config.ini` に永続化。
  3. AI 採点プロンプト、スコア抽出（`점수:` / `Score:` / `スコア:`）、内蔵論理キーワードを3言語対称に拡張。
- **Result**: 再起動不要の **KO / EN / JA リアルタイム切替**、韓国語原作台本の **整合性 100% 維持**、3言語同等の推理品質を達成しました。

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
